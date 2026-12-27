// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
//! Le bot commun : la clé reste chez le gardien, en ligne. Ici, on ne reçoit qu'un accès temporaire à son propre salon vocal.
use super::*;
use futures::{SinkExt, StreamExt};
use songbird::{id::{ChannelId as C, GuildId as G, UserId as U}, ConnectionInfo, Driver};
use tokio_tungstenite::{connect_async, tungstenite::{client::IntoClientRequest, Error as Ws, Message as Msg}};

fn faute(code: &str, t: impl ToString) -> i32 { dire(json!({"type":"erreur","code":code,"texte":t.to_string()})); 1 }
fn client() -> reqwest::Client { reqwest::Client::builder().timeout(Duration::from_secs(15)).user_agent("Parlote").build().unwrap_or_default() }
/// Le gardien se joint en https, sauf dans les essais, sur ce PC.
fn sure(u: &str) -> bool { u.starts_with("https://") || u.starts_with("http://127.0.0.1:") }

pub async fn principal(debut: Value, ordres: mpsc::UnboundedReceiver<Value>) -> i32 {
    // où est le gardien ? L'adresse est publiée sur la page de Parlote, pour pouvoir le déménager sans changer l'appli
    if let Some(u) = debut["annuaire"].as_str() {
        return match client().get(u).send().await { Err(e) => faute("reseau", e.without_url()), Ok(r) if !r.status().is_success() => faute("pas_ouvert", r.status()), Ok(r) => match r.json::<Value>().await { Ok(v) if v["gardien"].as_str().is_some_and(sure) => { dire(json!({"type":"annuaire","gardien":v["gardien"].as_str().unwrap().trim_end_matches('/')})); 0 } _ => faute("pas_ouvert", "adresse absente") } };
    }
    let base = debut["gardien"].as_str().unwrap_or("").to_string(); if !sure(&base) { return faute("gardien", "adresse refusée") }
    if debut["code"].is_string() {
        return match client().post(format!("{base}/jeton")).json(&json!({"code":debut["code"],"preuve":debut["preuve"]})).send().await { Err(e) => faute("reseau", e.without_url()), Ok(r) if !r.status().is_success() => faute("connexion", r.status()), Ok(r) => match r.json::<Value>().await { Ok(mut v) => { v["type"] = json!("connecte"); dire(v); 0 } Err(e) => faute("gardien", e.without_url()) } };
    }
    let jeton = debut["jeton"].as_str().unwrap_or("").to_string();
    if debut["oublier"] == true { let _ = client().post(format!("{base}/oublier")).bearer_auth(&jeton).send().await; dire(json!({"type":"fini"})); return 0 }
    ecouter(base, jeton, debut["accords"].clone(), debut["langue"].as_str().unwrap_or("fr").to_string(), ordres).await
}

async fn ecouter(base: String, jeton: String, accords: Value, langue: String, mut ordres: mpsc::UnboundedReceiver<Value>) -> i32 {
    let p: Partage = Arc::new(Mutex::new(Etat::default()));
    { let mut e = p.lock().unwrap(); for i in accords.as_array().into_iter().flatten() { if let Some(i) = i.as_str().and_then(|i| i.parse().ok()) { e.accords.insert(i, true); } } }
    let mut conduite = Driver::new(Config::default().decode_mode(DecodeMode::Decrypt));
    for e in [CoreEvent::SpeakingStateUpdate, CoreEvent::RtpPacket, CoreEvent::VoiceTick, CoreEvent::DriverConnect, CoreEvent::DriverDisconnect] { conduite.add_global_event(e.into(), Oreille(p.clone())) }
    let url = format!("{}/ecoute", base.replacen("http", "ws", 1)); let mut essais = 0u32; let mut branche: Option<ConnectionInfo> = None; let mut coupe: Option<Instant> = None; let mut refaire: Option<tokio::time::Instant> = None;
    loop {
        let mut q = match url.as_str().into_client_request() { Ok(q) => q, Err(e) => return faute("gardien", e) }; match format!("Bearer {jeton}").parse() { Ok(v) => { q.headers_mut().insert("Authorization", v); } Err(_) => return faute("connexion", "jeton illisible") }
        let r = tokio::select! { r = tokio::time::timeout(Duration::from_secs(15), connect_async(q)) => r, o = ordres.recv() => { if o.is_none_or(|o| o["ordre"] == "quitter") { conduite.leave(); dire(json!({"type":"fini"})); return 0 } continue } };
        let ws = match r { Ok(Ok((ws, _))) => Some(ws), Ok(Err(Ws::Http(r))) if r.status().as_u16() == 401 => { conduite.leave(); return faute("connexion", "le gardien ne reconnaît plus ce compte") } Ok(Err(Ws::Http(r))) if r.status().as_u16() == 500 => { conduite.leave(); return faute("cle_gardien", "clé absente") } Ok(Err(e)) => { eprintln!("gardien : {e}"); None } Err(_) => None };
        if let Some(ws) = ws {
            let (mut tx, mut rx) = ws.split(); let accords: Vec<String> = p.lock().unwrap().accords.iter().filter(|(_, o)| **o).map(|(i, _)| i.to_string()).collect();
            let mut vu = Instant::now(); let mut ping = tokio::time::interval(Duration::from_secs(20)); let _ = tx.send(Msg::text(json!({"ordre":"commencer","accords":accords,"langue":langue}).to_string())).await;
            loop { tokio::select! {
                _ = ping.tick() => { if vu.elapsed() > Duration::from_secs(65) || tx.send(Msg::text("{}")).await.is_err() || tx.send(Msg::Ping(Vec::new().into())).await.is_err() { break } }
                _ = relance().notified() => { refaire = Some(tokio::time::Instant::now() + Duration::from_secs(3)) } // si le bot vient d'être sorti par quelqu'un, le gardien nous le dira avant
                _ = tokio::time::sleep_until(refaire.unwrap_or_else(tokio::time::Instant::now)), if refaire.is_some() => { refaire = None; if branche.take().is_some() { conduite.leave(); let _ = tx.send(Msg::text(json!({"ordre":"rejoindre"}).to_string())).await; } }
                o = ordres.recv() => if o.is_none_or(|o| o["ordre"] == "quitter") { conduite.leave(); let _ = tx.send(Msg::text(json!({"ordre":"quitter"}).to_string())).await; let _ = tokio::time::timeout(Duration::from_secs(3), async { while let Some(Ok(m)) = rx.next().await { if m.is_close() { break } } }).await; dire(json!({"type":"fini"})); return 0 },
                m = rx.next() => { let t = match m { Some(Ok(Msg::Text(t))) => t, Some(Ok(Msg::Close(_))) | Some(Err(_)) | None => break, Some(Ok(_)) => { vu = Instant::now(); continue } }; vu = Instant::now(); essais = 0; coupe = None;
                    let Ok(v) = serde_json::from_str::<Value>(&t) else { continue }; let n = |k: &str| v[k].as_str().and_then(|x| x.parse::<u64>().ok()).unwrap_or(0);
                    match v["type"].as_str().unwrap_or("") {
                        "moi" => { p.lock().unwrap().moi = n("id"); }
                        "gens" => { let mut e = p.lock().unwrap(); e.gens = v["liste"].as_array().into_iter().flatten().filter_map(|g| Some((g["id"].as_str()?.parse().ok()?, Personne { nom: g["nom"].as_str()?.into(), bot: false }))).collect(); drop(e); dire(v) }
                        "accord" => { let mut e = p.lock().unwrap(); let (u, oui) = (n("id"), v["oui"] == true); e.accords.insert(u, oui); if !oui { let s: Vec<u32> = e.qui.iter().filter(|(_, x)| **x == u).map(|(s, _)| *s).collect(); for s in s { e.voix.remove(&s); } } drop(e); dire(v) }
                        "vocal" => { refaire = None; let (Some(g), Some(c), Some(u)) = (std::num::NonZeroU64::new(n("serveur")), std::num::NonZeroU64::new(n("salon")), std::num::NonZeroU64::new(n("bot"))) else { continue }; let s = |k: &str| v[k].as_str().unwrap_or("").to_string();
                            let i = ConnectionInfo { channel_id: C(c), endpoint: s("adresse"), guild_id: G(g), session_id: s("session"), token: s("jeton"), user_id: U(u) };
                            if branche.as_ref() != Some(&i) { branche = Some(i.clone()); { let mut e = p.lock().unwrap(); e.qui.clear(); e.voix.clear(); } let c = conduite.connect(i); tokio::spawn(async move { if let Err(e) = c.await { eprintln!("vocal : {e:?}"); relance().notify_one() } }); } else { dire(json!({"type":"etat","etat":"ecoute"})) } }
                        "raccroche" => { refaire = None; branche = None; conduite.leave(); let mut e = p.lock().unwrap(); e.qui.clear(); e.voix.clear(); }
                        "erreur" => { let c = v["code"].as_str().unwrap_or("").to_string(); dire(v); if c == "salon" { branche = None; conduite.leave() } else if c != "message" { conduite.leave(); return 1 } }
                        "fini" => { conduite.leave(); dire(v); return 0 }
                        _ => dire(v),
                    } }
            } }
        }
        // liaison perdue : la voix continue quelques secondes, le gardien garde la place
        let t = *coupe.get_or_insert_with(Instant::now); if t.elapsed() > Duration::from_secs(18) && branche.take().is_some() { conduite.leave() }
        essais += 1; if essais > 2 { dire(json!({"type":"etat","etat":"coupure"})) } if essais > 40 { conduite.leave(); return faute("gardien", "injoignable") }
        let d = Duration::from_millis(500 * (1u64 << essais.min(6))); tokio::select! { _ = tokio::time::sleep(d) => {}, o = ordres.recv() => if o.is_none_or(|o| o["ordre"] == "quitter") { conduite.leave(); dire(json!({"type":"fini"})); return 0 } }
    }
}

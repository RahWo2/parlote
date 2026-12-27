//! Le bot Discord de Parlote. Il rejoint le salon vocal de son propriétaire, demande l'accord de chacun,
//! et donne à Parlote la voix de chaque personne séparément (16 kHz mono).
//! Entrée : une ligne JSON avec la clé et les accords connus, puis des ordres. Sortie : des trames [type][longueur][contenu].
use serde_json::{json, Value};
use serenity::all::*;
use songbird::{driver::DecodeMode, events::context_data::DisconnectReason, Config, CoreEvent, Event as Ev, EventContext, EventHandler as Ecouteur, SerenityInit};
use std::collections::{BTreeMap, HashMap};
use std::io::{BufRead, Write};
use std::sync::{Arc, Mutex, OnceLock};
use std::time::{Duration, Instant};
use tokio::sync::{mpsc, Notify};
mod gardien;

fn trame(genre: u8, morceaux: &[&[u8]]) {
    static SORTIE: Mutex<()> = Mutex::new(());
    let n: usize = morceaux.iter().map(|m| m.len()).sum();
    let mut b = Vec::with_capacity(n + 5);
    b.push(genre);
    b.extend((n as u32).to_le_bytes());
    for m in morceaux { b.extend_from_slice(m) }
    let _g = SORTIE.lock().unwrap();
    let mut s = std::io::stdout().lock();
    if s.write_all(&b).and_then(|_| s.flush()).is_err() { std::process::exit(0) } // Parlote est fermé
}
fn dire(v: Value) { trame(b'J', &[v.to_string().as_bytes()]) }

// ---------- une voix : remet les paquets dans l'ordre et les décode ----------
struct Voix { dec: opus2::Decoder, suivant: Option<u16>, attente: BTreeMap<u16, (Vec<u8>, Instant)>, vu: Instant }
impl Voix {
    fn new() -> Option<Self> { Some(Self { dec: opus2::Decoder::new(16000, opus2::Channels::Mono).ok()?, suivant: None, attente: BTreeMap::new(), vu: Instant::now() }) }
    fn decoder(&mut self, p: &[u8], pcm: &mut Vec<i16>) {
        let mut b = [0i16; 1920]; // 120 ms, le plus long paquet Opus
        let place = if p.is_empty() { 320 } else { 1920 };
        if let Ok(n) = self.dec.decode(p, &mut b[..place], false) { pcm.extend_from_slice(&b[..n]) }
    }
    fn vider(&mut self, tout: bool, pcm: &mut Vec<i16>) {
        while let Some(s) = self.suivant {
            if let Some((p, _)) = self.attente.remove(&s) { self.decoder(&p, pcm); self.suivant = Some(s.wrapping_add(1)); continue }
            // un paquet manque : on l'attend 100 ms au plus, puis on comble le trou
            let Some((&k, a)) = self.attente.iter().min_by_key(|(k, _)| k.wrapping_sub(s)) else { break };
            if !tout && self.attente.len() < 6 && a.1.elapsed() < Duration::from_millis(100) { break }
            for _ in 0..k.wrapping_sub(s).min(5) { self.decoder(&[], pcm) }
            self.suivant = Some(k);
        }
    }
    fn paquet(&mut self, n: u16, p: &[u8], pcm: &mut Vec<i16>) {
        self.vu = Instant::now();
        let s = *self.suivant.get_or_insert(n);
        let ecart = n.wrapping_sub(s) as i16;
        if ecart.unsigned_abs() > 200 { self.vider(true, pcm); self.attente.clear(); self.suivant = Some(n) } else if ecart < 0 { return }
        self.attente.insert(n, (p.to_vec(), self.vu));
        self.vider(false, pcm);
    }
}

/// Un pseudo affiché tel quel dans Discord, sans mise en forme ni mention.
fn propre(n: &str) -> String { n.chars().flat_map(|c| match c { '*' | '_' | '`' | '~' | '|' | '\\' | '#' | '>' | '[' => vec!['\\', c], '@' | '<' => vec![c, '\u{200b}'], '\n' | '\r' => vec![' '], c => vec![c] }).collect() }

// ---------- état partagé ----------
#[derive(Clone, PartialEq)]
struct Personne { nom: String, bot: bool }
#[derive(Default)]
struct Etat { moi: u64, accords: HashMap<u64, bool>, salon: Option<(GuildId, ChannelId)>, chasse: Option<ChannelId>, message: Option<(ChannelId, MessageId)>, gens: BTreeMap<u64, Personne>, qui: HashMap<u32, u64>, voix: HashMap<u32, Voix>, bot: u64, nom_moi: String, arret: bool, ecrit: String }
type Partage = Arc<Mutex<Etat>>;
impl Etat {
    fn accord(&self, id: u64) -> bool { id == self.moi || self.accords.get(&id) == Some(&true) }
    fn noms(&self, f: impl Fn(u64) -> bool) -> String { self.gens.iter().filter(|(i, p)| !p.bot && f(**i)).map(|(_, p)| propre(&p.nom)).collect::<Vec<_>>().join(", ") }
    fn texte(&self) -> String {
        let oui = self.noms(|i| self.accord(i)); let non = self.noms(|i| !self.accord(i));
        let mut t = tr("**Parlote prend des notes de cet appel pour {}.**\nTa voix devient du texte sur son PC. Le son n’est jamais enregistré. Le texte est ensuite trié par Claude, une IA.\nSeuls ceux qui cliquent sur « J’accepte » sont notés. Tu peux changer d’avis quand tu veux.\n\n", "**Parlote is taking notes of this call for {}.**\nYour voice becomes text on their PC. The audio is never recorded. The text is then sorted by Claude, an AI.\nOnly people who click “I agree” are written down. You can change your mind at any time.\n\n").replace("{}", &self.nom_moi);
        if !oui.is_empty() { t += &format!("{}{oui}\n", tr("Notés : ", "Written down: ")) }
        if !non.is_empty() { t += &format!("{}{non}\n", tr("Pas notés : ", "Not written down: ")) }
        t
    }
    fn dire_gens(&self) { dire(json!({"type":"gens","liste":self.gens.iter().filter(|(_, p)| !p.bot).map(|(i, p)| json!({"id":i.to_string(),"nom":p.nom,"moi":*i==self.moi,"accord":self.accord(*i)})).collect::<Vec<_>>()})) }
}
static EN: std::sync::atomic::AtomicBool = std::sync::atomic::AtomicBool::new(false);
/// Les messages dans Discord suivent la langue de Parlote chez la personne qui prend les notes.
fn tr(f: &'static str, e: &'static str) -> &'static str { if EN.load(std::sync::atomic::Ordering::Relaxed) { e } else { f } }
fn boutons() -> Vec<CreateActionRow> { vec![CreateActionRow::Buttons(vec![CreateButton::new("oui").label(tr("J’accepte", "I agree")).style(ButtonStyle::Success), CreateButton::new("non").label(tr("Ne pas me noter", "Leave me out")).style(ButtonStyle::Secondary)])] }

// ---------- le salon vocal ----------
struct Oreille(Partage);
#[serenity::async_trait]
impl Ecouteur for Oreille {
    async fn act(&self, c: &EventContext<'_>) -> Option<Ev> {
        match c {
            EventContext::SpeakingStateUpdate(s) => if let Some(u) = s.user_id { let mut e = self.0.lock().unwrap(); if e.qui.insert(s.ssrc, u.0) != Some(u.0) { e.voix.remove(&s.ssrc); } },
            EventContext::RtpPacket(r) => {
                let p = r.rtp(); let n = p.get_sequence().0 .0; let ssrc = p.get_ssrc();
                let c = songbird::packet::Packet::payload(&p); let (a, z) = (r.payload_offset, c.len().saturating_sub(r.payload_end_pad)); if a >= z { return None }
                let mut e = self.0.lock().unwrap(); let Some(&u) = e.qui.get(&ssrc) else { return None };
                if !e.accord(u) || e.gens.get(&u).is_some_and(|g| g.bot) { e.voix.remove(&ssrc); return None } // pas d'accord : la voix est jetée sans être décodée
                if !e.voix.contains_key(&ssrc) { let v = Voix::new()?; e.voix.insert(ssrc, v); }
                let mut pcm = vec![]; e.voix.get_mut(&ssrc)?.paquet(n, &c[a..z], &mut pcm); drop(e); envoyer(u, &pcm);
            }
            EventContext::VoiceTick(_) => {
                let mut pret = vec![]; { let mut e = self.0.lock().unwrap(); let e = &mut *e; for (s, v) in e.voix.iter_mut() { if !v.attente.is_empty() { let mut pcm = vec![]; v.vider(false, &mut pcm); if let Some(u) = e.qui.get(s) { pret.push((*u, pcm)) } } } e.voix.retain(|_, v| v.vu.elapsed() < Duration::from_secs(120)); }
                for (u, pcm) in pret { envoyer(u, &pcm) }
            }
            EventContext::DriverConnect(_) => { { let mut e = self.0.lock().unwrap(); e.qui.clear(); e.voix.clear(); } dire(json!({"type":"etat","etat":"ecoute"})) }
            EventContext::DriverDisconnect(d) => { let voulu = matches!(d.reason, Some(DisconnectReason::Requested)) || d.reason.is_none(); if !voulu { dire(json!({"type":"coupure","texte":format!("{:?}", d.reason)})); relance().notify_one() } }
            _ => {}
        }
        None
    }
}
fn envoyer(u: u64, pcm: &[i16]) { if pcm.is_empty() { return } let b: Vec<u8> = pcm.iter().flat_map(|x| x.to_le_bytes()).collect(); trame(b'A', &[&u.to_le_bytes(), &b]) }
fn relance() -> &'static Notify { static N: OnceLock<Notify> = OnceLock::new(); N.get_or_init(Notify::new) }

/// Rejoint le salon où se trouve le propriétaire, le suit s'il change, et sort s'il part.
async fn suivre(ctx: &Context, p: &Partage, forcer: bool) {
    static UN: tokio::sync::Mutex<()> = tokio::sync::Mutex::const_new(()); let _un = UN.lock().await;
    let (moi, actuel, arret) = { let e = p.lock().unwrap(); (UserId::new(e.moi), e.salon, e.arret) };
    let but = if arret { None } else { ctx.cache.guilds().into_iter().find_map(|g| { let g = ctx.cache.guild(g)?; let v = g.voice_states.get(&moi)?; let c = v.channel_id?; Some((g.id, c)) }) };
    if but != actuel || forcer {
        let sb = songbird::get(ctx).await.expect("songbird");
        if let Some((g, _)) = actuel { if but.map(|b| b.0) != Some(g) { let _ = sb.remove(g).await; } }
        if but != actuel { clore(ctx, p, tr("Parlote a arrêté de prendre des notes dans ce salon.", "Parlote has stopped taking notes in this channel.")).await }
        { let mut e = p.lock().unwrap(); e.salon = None; e.qui.clear(); e.voix.clear(); if e.chasse.is_some() && e.chasse == but.map(|b| b.1) { return } e.chasse = None; e.salon = but } // sorti de ce salon par un modérateur : le bot n'insiste pas
        match but {
            None => if !arret { dire(json!({"type":"etat","etat":"attente"})) },
            Some((g, c)) => {
                let (serveur, salon) = ctx.cache.guild(g).map(|x| (x.name.clone(), x.channels.get(&c).map(|c| c.name.clone()).unwrap_or_default())).unwrap_or_default();
                dire(json!({"type":"etat","etat":"entree","serveur":serveur,"salon":salon}));
                let call = sb.get_or_insert(g);
                { let mut k = call.lock().await; k.remove_all_global_events(); for e in [CoreEvent::SpeakingStateUpdate, CoreEvent::RtpPacket, CoreEvent::VoiceTick, CoreEvent::DriverConnect, CoreEvent::DriverDisconnect] { k.add_global_event(e.into(), Oreille(p.clone())) } }
                if let Err(e) = sb.join(g, c).await { dire(json!({"type":"erreur","code":"salon","texte":format!("{e:?}")})); p.lock().unwrap().salon = None; let _ = sb.remove(g).await; return }
            }
        }
    }
    presents(ctx, p).await;
}
async fn presents(ctx: &Context, p: &Partage) {
    let Some((g, c)) = p.lock().unwrap().salon else { let mut e = p.lock().unwrap(); if !e.gens.is_empty() { e.gens.clear(); e.dire_gens() } return };
    let ids: Vec<(UserId, Option<Personne>)> = ctx.cache.guild(g).map(|x| x.voice_states.values().filter(|v| v.channel_id == Some(c) && v.user_id != ctx.cache.current_user().id).map(|v| (v.user_id, x.members.get(&v.user_id).or(v.member.as_ref()).map(|m| Personne { nom: m.display_name().to_string(), bot: m.user.bot }))).collect()).unwrap_or_default();
    let mut gens = BTreeMap::new();
    for (u, q) in ids { let q = match q { Some(q) => q, None => { let connu = p.lock().unwrap().gens.get(&u.get()).cloned(); match connu { Some(q) => q, None => match ctx.http.get_member(g, u).await { Ok(m) => Personne { nom: m.display_name().to_string(), bot: m.user.bot }, Err(_) => Personne { nom: "Ami".into(), bot: false } } } } }; gens.insert(u.get(), q); }
    { let mut e = p.lock().unwrap(); if e.gens != gens { e.gens = gens; e.dire_gens() } }
    annoncer(ctx, p).await;
}
/// Le message avec les boutons, dans la discussion du salon vocal.
async fn annoncer(ctx: &Context, p: &Partage) {
    let (salon, message, texte, deja) = { let e = p.lock().unwrap(); (e.salon, e.message, e.texte(), e.ecrit.clone()) }; let Some((_, c)) = salon else { return };
    if message.is_some() && texte == deja { return }
    p.lock().unwrap().ecrit = texte.clone();
    let r = match message { Some((c, m)) => c.edit_message(&ctx.http, m, EditMessage::new().content(texte).allowed_mentions(CreateAllowedMentions::new()).components(boutons())).await, None => c.send_message(&ctx.http, CreateMessage::new().content(texte).allowed_mentions(CreateAllowedMentions::new()).components(boutons()).flags(MessageFlags::SUPPRESS_NOTIFICATIONS)).await };
    match r { Ok(m) => p.lock().unwrap().message = Some((c, m.id)), Err(e) => dire(json!({"type":"erreur","code":"message","texte":e.to_string()})) }
}
async fn clore(ctx: &Context, p: &Partage, t: &str) { let m = { let mut e = p.lock().unwrap(); e.ecrit.clear(); e.message.take() }; if let Some((c, m)) = m { let _ = c.edit_message(&ctx.http, m, EditMessage::new().content(t).components(vec![])).await; } }

struct Bot { p: Partage, ctx: Arc<OnceLock<Context>> }
#[serenity::async_trait]
impl EventHandler for Bot {
    async fn ready(&self, ctx: Context, r: Ready) { self.p.lock().unwrap().bot = r.user.id.get(); let _ = self.ctx.set(ctx.clone()); dire(json!({"type":"pret","serveurs":r.guilds.len()})); if r.guilds.is_empty() { dire(json!({"type":"etat","etat":"sans_serveur"})) } }
    async fn guild_create(&self, ctx: Context, _: Guild, _: Option<bool>) { suivre(&ctx, &self.p, false).await; if self.p.lock().unwrap().salon.is_none() { dire(json!({"type":"etat","etat":"attente"})) } }
    async fn voice_state_update(&self, ctx: Context, vieux: Option<VoiceState>, v: VoiceState) {
        let (moi, bot, salon) = { let e = self.p.lock().unwrap(); (e.moi, e.bot, e.salon) }; let qui = v.user_id.get();
        if qui == bot { if let (Some((g, c)), None) = (salon, v.channel_id) { if v.guild_id == Some(g) && vieux.and_then(|x| x.channel_id) == Some(c) && !self.p.lock().unwrap().arret { { let mut e = self.p.lock().unwrap(); e.chasse = Some(c); e.salon = None; e.gens.clear(); } clore(&ctx, &self.p, tr("Parlote a arrêté de prendre des notes dans ce salon.", "Parlote has stopped taking notes in this channel.")).await; if let Some(sb) = songbird::get(&ctx).await { let _ = sb.remove(g).await; } dire(json!({"type":"etat","etat":"sorti"})) } } return }
        if qui == moi { suivre(&ctx, &self.p, false).await } else { let c = salon.map(|s| s.1); if c.is_some() && (v.channel_id == c || vieux.and_then(|x| x.channel_id) == c) { presents(&ctx, &self.p).await } }
    }
    async fn interaction_create(&self, ctx: Context, i: Interaction) {
        let Interaction::Component(c) = i else { return }; let u = c.user.id.get(); let oui = c.data.custom_id == "oui";
        let texte = { let mut e = self.p.lock().unwrap(); if u != e.moi { e.accords.insert(u, oui); if !oui { let s: Vec<u32> = e.qui.iter().filter(|(_, x)| **x == u).map(|(s, _)| *s).collect(); for s in s { e.voix.remove(&s); } } let nom = e.gens.get(&u).map(|g| g.nom.clone()).unwrap_or_else(|| c.user.name.clone()); dire(json!({"type":"accord","id":u.to_string(),"nom":nom,"oui":oui})); e.dire_gens() } let t = e.texte(); e.ecrit = t.clone(); t };
        let _ = c.create_response(&ctx.http, CreateInteractionResponse::UpdateMessage(CreateInteractionResponseMessage::new().content(texte).components(boutons()))).await;
    }
}

fn erreur(e: &serenity::Error) -> Value {
    let t = e.to_string(); let cle = match e { serenity::Error::Http(HttpError::UnsuccessfulRequest(r)) => r.status_code.as_u16() == 401, serenity::Error::Gateway(GatewayError::InvalidAuthentication) => true, serenity::Error::Http(HttpError::InvalidHeader(_)) => true, _ => false };
    json!({"type":"erreur","code":if cle { "cle" } else { "reseau" },"texte":t})
}
async fn principal(debut: Value, mut ordres: mpsc::UnboundedReceiver<Value>) -> i32 {
    EN.store(debut["langue"] == "en", std::sync::atomic::Ordering::Relaxed);
    if debut["annuaire"].is_string() || debut["gardien"].is_string() { return gardien::principal(debut, ordres).await }
    let cle = debut["cle"].as_str().unwrap_or("").trim().to_string(); let essai = std::env::var("PARLOTE_TEST_DISCORD").ok();
    let http = || { let h = HttpBuilder::new(&cle); match &essai { Some(u) => h.proxy(u.clone()).ratelimiter_disabled(true), None => h }.build() };
    let h = http(); let app = match h.get_current_application_info().await { Ok(a) => a, Err(e) => { dire(erreur(&e)); return 1 } };
    let moi = app.team.as_ref().map(|t| t.owner_user_id.get()).or(app.owner.as_ref().map(|o| o.id.get())).unwrap_or(0);
    let nom_moi = app.owner.as_ref().filter(|_| app.team.is_none()).map(|o| o.global_name.clone().unwrap_or_else(|| o.name.clone())).unwrap_or_else(|| tr("son créateur", "its owner").into());
    let serveurs = match h.get_guilds(None, None).await { Ok(g) => g, Err(e) => { dire(erreur(&e)); return 1 } };
    dire(json!({"type":"moi","app":app.id.to_string(),"nom":app.name,"proprio":nom_moi,"serveurs":serveurs.iter().map(|g| g.name.clone()).collect::<Vec<_>>()}));
    if debut["verifier"] == true { return 0 }
    let p: Partage = Arc::new(Mutex::new(Etat { moi, nom_moi, accords: debut["accords"].as_array().into_iter().flatten().filter_map(|x| Some((x.as_str()?.parse().ok()?, true))).collect(), ..Default::default() }));
    let ctx = Arc::new(OnceLock::new());
    let mut client = match ClientBuilder::new_with_http(http(), GatewayIntents::GUILDS | GatewayIntents::GUILD_VOICE_STATES).event_handler(Bot { p: p.clone(), ctx: ctx.clone() }).register_songbird_from_config(Config::default().decode_mode(DecodeMode::Decrypt)).await { Ok(c) => c, Err(e) => { dire(erreur(&e)); return 1 } };
    let gerant = client.shard_manager.clone();
    { let (p, ctx) = (p.clone(), ctx.clone()); tokio::spawn(async move { loop { relance().notified().await; tokio::time::sleep(Duration::from_secs(3)).await; if let Some(c) = ctx.get() { if p.lock().unwrap().salon.is_some() { suivre(c, &p, true).await } } } }); }
    let mut tache = tokio::spawn(async move { client.start().await });
    loop {
        tokio::select! {
            r = &mut tache => { if let Ok(Err(e)) = r { dire(erreur(&e)); return 1 } return 0 }
            o = ordres.recv() => match o { Some(o) if o["ordre"] != "quitter" => {}, _ => {
                p.lock().unwrap().arret = true; let fin = async { if let Some(c) = ctx.get() { clore(c, &p, tr("Parlote a arrêté de prendre des notes.", "Parlote has stopped taking notes.")).await; suivre(c, &p, false).await } gerant.shutdown_all().await };
                let _ = tokio::time::timeout(Duration::from_secs(4), fin).await; dire(json!({"type":"fini"})); return 0
            } }
        }
    }
}

#[no_mangle]
pub extern "C" fn parlote_bot() -> i32 {
    let (tx, rx) = mpsc::unbounded_channel(); let mut l = String::new();
    if std::io::stdin().lock().read_line(&mut l).is_err() { return 2 } let Ok(debut) = serde_json::from_str::<Value>(&l) else { return 2 };
    std::thread::spawn(move || { for l in std::io::stdin().lock().lines() { let Ok(l) = l else { break }; if let Ok(v) = serde_json::from_str(&l) { if tx.send(v).is_err() { break } } } }); // l'entrée se ferme : Parlote est parti, le bot aussi
    let r = tokio::runtime::Builder::new_multi_thread().worker_threads(2).enable_all().build().map(|t| { let c = t.block_on(principal(debut, rx)); t.shutdown_timeout(Duration::from_millis(500)); c }); r.unwrap_or(3)
}

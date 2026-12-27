// Le gardien du bot Discord de Parlote.
// Il garde la clé du bot, vérifie qui se connecte et donne à chaque PC un accès temporaire à SON salon vocal.
// Aucun son ne passe ici : le PC de la personne qui lance l'écoute se branche directement sur Discord.
import { DurableObject } from "cloudflare:workers";

const CHEMINS = ["/connexion", "/retour", "/jeton", "/ecoute", "/oublier"];
const JOUR = 864e5, MAX_ECOUTES = 80;
/** Les pages suivent la langue du navigateur : français, sinon anglais. */
const fr = q => /^fr\b/i.test(q.headers.get("Accept-Language") || "");

export default {
  async fetch(q, env) {
    const c = new URL(q.url).pathname;
    if (c === "/") return fr(q) ? page("fr", "Le gardien de Parlote", "Ce petit programme garde la clé du bot. Pour prendre des notes, ouvre l’appli Parlote sur ton PC. Pour le propriétaire du bot : sur le site de Discord, dans OAuth2, active « Client public » et ajoute cette redirection : " + new URL(q.url).origin + "/retour")
      : page("en", "The Parlote guardian", "This small program keeps the bot token. To take notes, open the Parlote app on your PC. For the bot owner: on the Discord site, in OAuth2, turn on “Public Client” and add this redirect: " + new URL(q.url).origin + "/retour");
    if (!CHEMINS.includes(c)) return new Response("Not found", { status: 404 });
    return env.GARDIEN.get(env.GARDIEN.idFromName("gardien"), { locationHint: "weur" }).fetch(q);
  },
};

const html = t => t.replace(/[&<>"]/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" })[c]);
const page = (langue, titre, texte, status = 200) => new Response(`<!doctype html><html lang="${langue}"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>${html(titre)}</title><style>body{margin:0;min-height:100vh;display:grid;place-content:center;padding:24px;background:#18233a;color:#e8eef7;font:17px/1.5 system-ui,sans-serif}h1{font-size:30px;line-height:1.15;letter-spacing:-.02em;margin:0 0 10px}p{margin:0;max-width:46ch;color:#a3b2cb;overflow-wrap:anywhere}</style><h1>${html(titre)}</h1><p>${html(texte)}</p></html>`, { status, headers: { "Content-Type": "text/html; charset=utf-8", "Content-Security-Policy": "default-src 'none'; style-src 'unsafe-inline'; frame-ancestors 'none'", "Referrer-Policy": "no-referrer", "Cache-Control": "no-store" } });
const json = (o, status = 200) => new Response(JSON.stringify(o), { status, headers: { "Content-Type": "application/json", "Cache-Control": "no-store" } });
const hexa = b => [...new Uint8Array(b)].map(x => x.toString(16).padStart(2, "0")).join("");
const hasard = () => hexa(crypto.getRandomValues(new Uint8Array(32)));
const sha = t => crypto.subtle.digest("SHA-256", new TextEncoder().encode(t));
const b64 = b => btoa(String.fromCharCode(...new Uint8Array(b))).replace(/\+/g, "-").replace(/\//g, "_").replace(/=+$/, "");
const attends = ms => new Promise(r => setTimeout(r, ms));
/** Un pseudo affiché tel quel dans Discord, sans mise en forme ni mention. */
const propre = n => n.replace(/[\n\r]/g, " ").replace(/[*_`~|\\#>[]/g, "\\$&").replace(/[@<]/g, "$&\u200b");
const boutons = en => [{ type: 1, components: [{ type: 2, style: 3, label: en ? "I agree" : "J’accepte", custom_id: "oui" }, { type: 2, style: 2, label: en ? "Leave me out" : "Ne pas me noter", custom_id: "non" }] }];
/** Les messages dans Discord suivent la langue de Parlote chez la personne qui prend les notes. */
const FINI = { fr: "Parlote a arrêté de prendre des notes.", en: "Parlote has stopped taking notes." };

export class Gardien extends DurableObject {
  constructor(ctx, env) {
    super(ctx, env);
    this.sql = ctx.storage.sql;
    this.sql.exec("CREATE TABLE IF NOT EXISTS sessions(h TEXT PRIMARY KEY, id TEXT, nom TEXT, vu INTEGER); CREATE TABLE IF NOT EXISTS attentes(k TEXT PRIMARY KEY, v TEXT, fin INTEGER)");
    this.api = env.DISCORD_API || "https://discord.com/api/v10"; this.site = env.DISCORD_SITE || "https://discord.com";
    this.ecoutes = new Map();  // id Discord -> écoute en cours
    this.serveurs = new Map(); // id du serveur -> { nom, salons, voix, gens }
    this.passe = null;         // la liaison avec Discord, ouverte seulement quand quelqu'un écoute
  }

  // ---------- Discord, en requêtes ----------
  async discord(methode, chemin, corps, auth = "Bot " + this.env.DISCORD_CLE) {
    for (let essai = 0; ; essai++) {
      const r = await fetch(this.api + chemin, { method: methode, headers: { ...(auth ? { Authorization: auth } : {}), "User-Agent": "DiscordBot (https://github.com/RahWo2/parlote, 1.0)", ...(corps ? { "Content-Type": corps instanceof URLSearchParams ? "application/x-www-form-urlencoded" : "application/json" } : {}) }, body: corps ? (corps instanceof URLSearchParams ? corps.toString() : JSON.stringify(corps)) : undefined });
      if (r.status === 429 && essai < 2) { const d = Number(r.headers.get("Retry-After")) || 1; if (d <= 5) { await attends(d * 1000 + 100); continue; } }
      const t = await r.text(); let j = null; try { j = JSON.parse(t); } catch { }
      if (!r.ok) throw Object.assign(new Error(`${methode} ${chemin.replace(/[\w-]{40,}/g, "…")} : ${r.status}`), { code: r.status, detail: j });
      return j;
    }
  }
  async appli() { return this._appli ||= await this.discord("GET", "/applications/@me").then(a => ({ id: a.id, nom: a.name })); }

  // ---------- requêtes de Parlote et du navigateur ----------
  async fetch(q) {
    const u = new URL(q.url), dit = (f, e, status) => fr(q) ? page("fr", ...f, status) : page("en", ...e, status);
    try {
      if (!this.env.DISCORD_CLE) return u.pathname === "/connexion" ? dit(["Il manque la clé du bot", "Ajoute DISCORD_CLE dans les secrets de ce programme, sur Cloudflare."], ["The bot token is missing", "Add DISCORD_CLE to this program’s secrets, on Cloudflare."], 500) : json({ erreur: "cle" }, 500);
      if (u.pathname === "/connexion" && q.method === "GET") return await this.connexion(u, dit);
      if (u.pathname === "/retour" && q.method === "GET") return await this.retour(u, dit);
      if (u.pathname === "/jeton" && q.method === "POST") return await this.jeton(await q.json());
      const s = await this.qui(q);
      if (!s) return json({ erreur: "connexion" }, 401);
      if (u.pathname === "/oublier" && q.method === "POST") { this.sql.exec("DELETE FROM sessions WHERE h=?", s.h); const e = this.ecoutes.get(s.id); if (e) this.finir(e, "fini"); return json({}); }
      if (u.pathname === "/ecoute" && q.headers.get("Upgrade") === "websocket") return this.ecouter(s);
      return json({ erreur: "demande" }, 400);
    } catch (e) { console.log("erreur", u.pathname, e.message); return u.pathname === "/connexion" || u.pathname === "/retour" ? dit(["La connexion n’a pas marché", "Discord ne répond pas comme prévu. Réessaie dans une minute depuis Parlote."], ["The sign-in didn’t work", "Discord isn’t answering as expected. Try again from Parlote in a minute."], 502) : json({ erreur: "gardien" }, 502); }
  }
  garder(v, ms) { const k = hasard(); this.sql.exec("DELETE FROM attentes WHERE fin<?", Date.now()); this.sql.exec("INSERT INTO attentes VALUES(?,?,?)", k, JSON.stringify(v), Date.now() + ms); return k; }
  reprendre(k) { const r = this.sql.exec("DELETE FROM attentes WHERE k=? RETURNING v,fin", String(k || "")).toArray()[0]; return r && r.fin > Date.now() ? JSON.parse(r.v) : null; } // ne sert qu'une fois

  /** Étape 1 : Parlote ouvre cette page dans le navigateur, on envoie la personne sur Discord. */
  async connexion(u, dit) {
    const port = Number(u.searchParams.get("port")), defi = u.searchParams.get("defi") || "";
    if (!Number.isInteger(port) || port < 1024 || port > 65535 || !/^[0-9a-f]{64}$/.test(defi)) return dit(["Ouvre Parlote d’abord", "Cette page s’ouvre depuis l’appli Parlote, avec le bouton « Se connecter avec Discord »."], ["Open Parlote first", "This page opens from the Parlote app, with the “Sign in with Discord” button."], 400);
    this.sql.exec("DELETE FROM attentes WHERE fin<?", Date.now()); if (this.sql.exec("SELECT COUNT(*) n FROM attentes").one().n > 2000) return dit(["Trop de demandes", "Réessaie dans quelques minutes."], ["Too many requests", "Try again in a few minutes."], 429);
    const secret = hasard(), etat = this.garder({ port, defi, secret, genre: "discord" }, 6e5), a = await this.appli();
    const d = new URL(this.site + "/oauth2/authorize"); d.search = new URLSearchParams({ client_id: a.id, response_type: "code", scope: "identify", redirect_uri: u.origin + "/retour", state: etat, code_challenge: b64(await sha(secret)), code_challenge_method: "S256" });
    return Response.redirect(d.toString(), 302);
  }
  /** Étape 2 : Discord nous renvoie la personne. On la ramène vers Parlote, sur SON PC, avec un code qui ne sert qu'une fois. */
  async retour(u, dit) {
    const a = this.reprendre(u.searchParams.get("state")); if (!a || a.genre !== "discord") return dit(["Cette page a expiré", "Retourne dans Parlote et clique à nouveau sur « Se connecter avec Discord »."], ["This page has expired", "Go back to Parlote and click “Sign in with Discord” again."], 400);
    const code = u.searchParams.get("code"); if (!code) return dit(["Connexion annulée", "Tu peux fermer cet onglet. Pour réessayer, retourne dans Parlote."], ["Sign-in cancelled", "You can close this tab. To try again, go back to Parlote."]);
    const app = await this.appli(), p = new URLSearchParams({ client_id: app.id, grant_type: "authorization_code", code, redirect_uri: u.origin + "/retour", code_verifier: a.secret }); if (this.env.DISCORD_SECRET) p.set("client_secret", this.env.DISCORD_SECRET);
    let t; try { t = await this.discord("POST", "/oauth2/token", p, ""); } catch (e) { console.log("jeton refusé", JSON.stringify(e.detail)); return dit(["Discord a refusé la connexion", "Pour le propriétaire du bot : dans OAuth2, active « Public Client » et ajoute l’adresse " + u.origin + "/retour dans les redirections."], ["Discord refused the sign-in", "For the bot owner: in OAuth2, turn on “Public Client” and add " + u.origin + "/retour to the redirects."], 502); }
    const m = await this.discord("GET", "/users/@me", null, "Bearer " + t.access_token);
    const k = this.garder({ genre: "parlote", defi: a.defi, id: m.id, nom: m.global_name || m.username }, 12e4);
    return Response.redirect(`http://127.0.0.1:${a.port}/connexion?code=${k}`, 302);
  }
  /** Étape 3 : Parlote prouve que c'est bien elle qui a commencé, et reçoit son jeton. */
  async jeton(c) {
    const a = this.reprendre(c && c.code); if (!a || a.genre !== "parlote" || hexa(await sha(String(c.preuve || ""))) !== a.defi) return json({ erreur: "connexion" }, 400);
    const j = hasard(); this.sql.exec("DELETE FROM sessions WHERE vu<?", Date.now() - 180 * JOUR); this.sql.exec("INSERT INTO sessions VALUES(?,?,?,?)", hexa(await sha(j)), a.id, a.nom, Date.now()); // seule l'empreinte du jeton est gardée
    const app = await this.appli(); return json({ jeton: j, id: a.id, nom: a.nom, app: app.id, bot: app.nom });
  }
  async qui(q) {
    const j = (q.headers.get("Authorization") || "").replace(/^Bearer /, ""); if (!/^[0-9a-f]{64}$/.test(j)) return null;
    const h = hexa(await sha(j)), s = this.sql.exec("SELECT id,nom,vu FROM sessions WHERE h=?", h).toArray()[0]; if (!s) return null;
    if (Date.now() - s.vu > JOUR) this.sql.exec("UPDATE sessions SET vu=? WHERE h=?", Date.now(), h); return { ...s, h };
  }

  // ---------- écoutes : un PC branché = une personne qui prend des notes ----------
  ecouter(s) {
    const [client, ws] = Object.values(new WebSocketPair()); ws.accept(); let e = this.ecoutes.get(s.id);
    if (!e && this.ecoutes.size >= MAX_ECOUTES) { ws.send(JSON.stringify({ type: "erreur", code: "plein" })); ws.close(1013, "plein"); return new Response(null, { status: 101, webSocket: client }); }
    if (e) { clearTimeout(e.depart); e.depart = null; if (e.ws) { const v = e.ws; e.ws = null; this.dire({ ws: v }, { type: "erreur", code: "ailleurs" }); try { v.close(4001, "ailleurs"); } catch { } } } // reprise après une coupure, ou autre PC
    else { e = { id: s.id, nom: s.nom, accords: new Set(), langue: "fr", salon: null, message: null, gens: new Map(), voix: null, chasse: null, ecrit: "" }; this.ecoutes.set(s.id, e); }
    e.ws = ws; e.vu = Date.now(); const reprise = !!e.salon; let commence = false;
    const partir = () => { if (e.ws !== ws) return; e.ws = null; e.depart = setTimeout(() => this.finir(e), 20000); }; // une petite coupure d'Internet ne fait pas sortir le bot
    ws.addEventListener("message", async m => {
      if (e.ws !== ws) return; e.vu = Date.now(); if (typeof m.data !== "string" || m.data.length > 20000) return; let o; try { o = JSON.parse(m.data); } catch { return; }
      try {
        if (o.ordre === "commencer" && !commence) { commence = true; e.langue = o.langue === "en" ? "en" : "fr"; for (const i of Array.isArray(o.accords) ? o.accords.slice(0, 500) : []) if (/^\d{1,20}$/.test(i)) e.accords.add(i); this.dire(e, { type: "moi", id: e.id, nom: e.nom }); if (reprise) { this.etatSalon(e); this.vocal(e); this.presents(e, true); } else { this.brancher(); if (this.passe?.pret) this.suivre(e); else this.dire(e, { type: "etat", etat: "connexion" }); } }
        if (o.ordre === "rejoindre" && e.salon && Date.now() - (e.relance || 0) > 4000) { e.relance = Date.now(); this.rejoindre(e, true); }
        if (o.ordre === "quitter") { await this.finir(e, "fini"); }
      } catch (x) { console.log("ordre", x.message); }
    });
    ws.addEventListener("close", partir); ws.addEventListener("error", partir);
    this.menage ||= setInterval(() => { for (const x of this.ecoutes.values()) if (x.ws && Date.now() - x.vu > 75000) { const v = x.ws; x.ws = null; try { v.close(1001, "silence"); } catch { } x.depart = setTimeout(() => this.finir(x), 5000); } }, 30000);
    return new Response(null, { status: 101, webSocket: client });
  }
  dire(e, o) { try { e.ws?.send(JSON.stringify(o)); } catch { } }
  async finir(e, mot) {
    if (this.ecoutes.get(e.id) !== e) return; this.ecoutes.delete(e.id); clearTimeout(e.depart); clearTimeout(e.delai);
    const s = e.salon; e.salon = null; if (s) { this.sortir(s.g); await this.clore(e, s, FINI[e.langue]).catch(() => { }); }
    if (mot) this.dire(e, { type: mot }); try { e.ws?.close(1000, "fini"); } catch { } e.ws = null; this.libere();
    if (!this.ecoutes.size) { clearInterval(this.menage); this.menage = null; clearTimeout(this.repos); this.repos = setTimeout(() => { if (!this.ecoutes.size) this.debrancher(); }, 15000); }
  }
  /** Une place s'est libérée sur un serveur : ceux qui attendaient peuvent essayer. */
  libere() { for (const e of this.ecoutes.values()) if (!e.salon) this.suivre(e); }
  ou(id) { for (const [g, s] of this.serveurs) { const c = s.voix.get(id); if (c && s.salons.has(c)) return { g, c }; } return null; }
  chez(g) { for (const e of this.ecoutes.values()) if (e.salon?.g === g) return e; return null; }

  /** Le bot va dans le salon de la personne, la suit si elle change, et sort si elle part. */
  suivre(e) {
    if (this.ecoutes.get(e.id) !== e) return; const but = this.ou(e.id), a = e.salon; if (e.chasse && e.chasse !== but?.c) e.chasse = null;
    if (a && but && a.g === but.g && a.c === but.c) return void this.presents(e);
    if (a) { e.salon = null; e.voix = null; clearTimeout(e.delai); this.dire(e, { type: "raccroche" }); this.clore(e, a, e.langue === "en" ? "Parlote has stopped taking notes in this channel." : "Parlote a arrêté de prendre des notes dans ce salon.").catch(() => { }); if (but?.g !== a.g) { this.sortir(a.g); setTimeout(() => this.libere(), 500); } }
    if (!but) { this.dire(e, { type: "etat", etat: "attente" }); return void this.presents(e); }
    if (e.chasse) return; const autre = this.chez(but.g);
    if (autre) { this.dire(e, { type: "etat", etat: "pris", par: autre.nom }); return void this.presents(e); }
    e.salon = but; e.voix = {}; this.etatSalon(e); this.rejoindre(e); this.presents(e);
  }
  etatSalon(e) { const s = this.serveurs.get(e.salon.g); this.dire(e, { type: "etat", etat: "entree", serveur: s?.nom || "", salon: s?.salons.get(e.salon.c) || "" }); }
  async rejoindre(e, refaire) {
    const s = e.salon; if (!s) return; if (refaire) { e.voix = {}; this.sortir(s.g); await attends(700); if (e.salon !== s) return; }
    this.envoyer(4, { guild_id: s.g, channel_id: s.c, self_mute: false, self_deaf: false }); clearTimeout(e.delai);
    e.delai = setTimeout(() => { if (e.salon === s && !(e.voix.session && e.voix.jeton)) { e.salon = null; this.sortir(s.g); this.clore(e, s, e.langue === "en" ? "Parlote couldn’t enter this channel." : "Parlote n’a pas pu entrer dans ce salon.").catch(() => { }); this.dire(e, { type: "erreur", code: "salon" }); } }, 10000);
  }
  sortir(g) { this.envoyer(4, { guild_id: g, channel_id: null, self_mute: false, self_deaf: false }); }
  vocal(e) { const v = e.voix, s = e.salon; if (s && v?.session && v.jeton && v.adresse) { clearTimeout(e.delai); this.dire(e, { type: "vocal", serveur: s.g, salon: s.c, bot: this.moi, session: v.session, jeton: v.jeton, adresse: v.adresse }); } }

  // ---------- qui est là, qui a dit oui ----------
  accord(e, i) { return i === e.id || e.accords.has(i); }
  async presents(e, forcer) {
    const s = e.salon; let gens = new Map();
    if (s) { const x = this.serveurs.get(s.g); for (const [i, c] of x?.voix || []) if (c === s.c && i !== this.moi) { let m = x.gens.get(i); if (!m) { m = await this.discord("GET", `/guilds/${s.g}/members/${i}`).then(this.personne).catch(() => ({ nom: e.langue === "en" ? "Friend" : "Ami", bot: false })); x.gens.set(i, m); } gens.set(i, m); } }
    if (e.salon !== s) return; const l = [...gens].filter(([, m]) => !m.bot).map(([i, m]) => ({ id: i, nom: m.nom, moi: i === e.id, accord: this.accord(e, i) })), t = JSON.stringify(l);
    e.gens = gens; if (t !== e.liste || forcer) { e.liste = t; this.dire(e, { type: "gens", liste: l }); } if (s) await this.annoncer(e);
  }
  personne(m) { return { nom: m.nick || m.user.global_name || m.user.username, bot: !!m.user.bot }; }
  texte(e) {
    const noms = oui => [...e.gens].filter(([i, m]) => !m.bot && this.accord(e, i) === oui).map(([, m]) => propre(m.nom)).join(", "), oui = noms(true), non = noms(false);
    if (e.langue === "en") return `**Parlote is taking notes of this call for ${propre(e.nom)}.**\nYour voice becomes text on their PC. The audio is never recorded. The text is then sorted by Claude, an AI.\nOnly people who click “I agree” are written down. You can change your mind at any time.\n${oui ? "\nWritten down: " + oui : ""}${non ? "\nNot written down: " + non : ""}`.slice(0, 1990);
    return `**Parlote prend des notes de cet appel pour ${propre(e.nom)}.**\nTa voix devient du texte sur son PC. Le son n’est jamais enregistré. Le texte est ensuite trié par Claude, une IA.\nSeuls ceux qui cliquent sur « J’accepte » sont notés. Tu peux changer d’avis quand tu veux.\n${oui ? "\nNotés : " + oui : ""}${non ? "\nPas notés : " + non : ""}`.slice(0, 1990);
  }
  async annoncer(e) { // un message à la fois, toujours avec la dernière liste
    if (e.annonce) { e.encore = true; return; } e.annonce = true;
    try { do { e.encore = false; const s = e.salon, t = this.texte(e); if (!s || (e.message && t === e.ecrit)) break; e.ecrit = t; const c = { content: t, components: boutons(e.langue === "en"), allowed_mentions: { parse: [] } };
      if (e.message) await this.discord("PATCH", `/channels/${s.c}/messages/${e.message}`, c); else { const m = await this.discord("POST", `/channels/${s.c}/messages`, { ...c, flags: 4096 }); if (e.salon === s) e.message = m.id; else await this.discord("PATCH", `/channels/${s.c}/messages/${m.id}`, { content: FINI[e.langue], components: [] }); } } while (e.encore); }
    catch (x) { console.log("message", x.message); if (e.salon && !e.message) this.dire(e, { type: "erreur", code: "message" }); } finally { e.annonce = false; }
  }
  async clore(e, s, t) { const m = e.message; e.message = null; e.ecrit = ""; if (m) await this.discord("PATCH", `/channels/${s.c}/messages/${m}`, { content: t, components: [] }); }
  async clic(i) {
    if (i.type !== 3 || !["oui", "non"].includes(i.data?.custom_id)) return; const u = i.member?.user || i.user, e = [...this.ecoutes.values()].find(x => x.message === i.message?.id); let r = { type: 7, data: { content: FINI[i.locale === "fr" ? "fr" : "en"], components: [] } };
    if (e) { const oui = i.data.custom_id === "oui"; if (u.id !== e.id) { oui ? e.accords.add(u.id) : e.accords.delete(u.id); this.dire(e, { type: "accord", id: u.id, nom: i.member ? this.personne(i.member).nom : u.username, oui }); } const t = this.texte(e); e.ecrit = t; r = { type: 7, data: { content: t, components: boutons(e.langue === "en"), allowed_mentions: { parse: [] } } }; this.presents(e, true); }
    await this.discord("POST", `/interactions/${i.id}/${i.token}/callback`, r, "").catch(x => console.log("clic", x.message));
  }

  // ---------- la passerelle de Discord ----------
  envoyer(op, d) { try { this.passe?.ws?.send(JSON.stringify({ op, d })); } catch { } }
  debrancher() { const p = this.passe; this.passe = null; this.serveurs.clear(); clearTimeout(p?.bat); try { p?.ws?.close(1000, "repos"); } catch { } }
  async brancher(reprise) {
    clearTimeout(this.repos); if (this.passe && !reprise) return; const p = { seq: reprise?.seq ?? null, session: reprise?.session || "", retour: reprise?.retour || "", pret: false, essais: reprise?.essais || 0 }; this.passe = p;
    try {
      let a = p.retour; if (!a) { a = (await this.discord("GET", "/gateway/bot")).url; } if (this.passe !== p) return;
      const r = await fetch(a.replace(/^ws/, "http").replace(/\/$/, "") + "/?v=10&encoding=json", { headers: { Upgrade: "websocket" } }); if (!r.webSocket) throw new Error("passerelle " + r.status); if (this.passe !== p) return void r.webSocket.accept();
      const ws = p.ws = r.webSocket; ws.accept(); ws.addEventListener("message", m => { try { this.recu(p, JSON.parse(m.data)); } catch (x) { console.log("passerelle", x.message); } }); ws.addEventListener("close", c => this.perdu(p, c.code)); ws.addEventListener("error", () => this.perdu(p, 0));
    } catch (x) { console.log("passerelle", x.message); if (x.code === 401) { this.passe = null; for (const e of [...this.ecoutes.values()]) { this.dire(e, { type: "erreur", code: "cle_gardien" }); this.finir(e); } return; } this.perdu(p, 0); }
  }
  perdu(p, code) {
    if (this.passe !== p || p.fini) return; p.fini = true; clearTimeout(p.bat); clearTimeout(p.secours); if (!this.ecoutes.size) { this.passe = null; return; }
    if (code === 4004 || code === 4013 || code === 4014) { this.passe = null; for (const e of [...this.ecoutes.values()]) { this.dire(e, { type: "erreur", code: "cle_gardien" }); this.finir(e); } return; }
    const garder = p.session && ![4007, 4009, 1000, 1001].includes(code), n = p.essais + 1; setTimeout(() => { if (this.passe === p) { if (!garder) this.oublierServeurs(); this.brancher({ essais: n, ...(garder ? { seq: p.seq, session: p.session, retour: p.retour } : {}) }); } }, Math.min(1000 * 2 ** Math.min(n, 5), 30000) * (0.5 + Math.random() / 2));
  }
  /** La session avec Discord est perdue : le bot n'est plus dans aucun salon, on repart de zéro. */
  oublierServeurs() { this.serveurs.clear(); for (const e of this.ecoutes.values()) { if (e.salon) { this.dire(e, { type: "raccroche" }); this.clore(e, e.salon, "Parlote a été coupé un instant.").catch(() => { }); } e.salon = null; e.voix = null; this.dire(e, { type: "etat", etat: "connexion" }); } }
  recu(p, m) {
    if (this.passe !== p) return; if (m.s) p.seq = m.s;
    if (m.op === 10) { const d = m.d.heartbeat_interval, bat = () => { if (p.sourd) { try { p.ws.close(4000, "sourd"); } catch { } return this.perdu(p, 4000); } p.sourd = true; this.envoyer(1, p.seq); p.bat = setTimeout(bat, d); }; p.bat = setTimeout(bat, d * Math.random());
      if (p.session) this.envoyer(6, { token: this.env.DISCORD_CLE, session_id: p.session, seq: p.seq }); else this.envoyer(2, { token: this.env.DISCORD_CLE, intents: 129, large_threshold: 50, properties: { os: "linux", browser: "parlote", device: "parlote" }, presence: { status: "online", afk: false, since: null, activities: [{ name: "vos idées", type: 2 }] } }); }
    else if (m.op === 11) p.sourd = false;
    else if (m.op === 1) this.envoyer(1, p.seq);
    else if (m.op === 7) { try { p.ws.close(4000, "reprise"); } catch { } this.perdu(p, 4000); }
    else if (m.op === 9) { if (!m.d) { p.session = ""; p.retour = ""; } try { p.ws.close(4000, "session"); } catch { } this.perdu(p, 4000); }
    else if (m.op === 0) this.evenement(p, m.t, m.d);
  }
  evenement(p, t, d) {
    if (t === "READY") { p.session = d.session_id; p.retour = d.resume_gateway_url; p.essais = 0; p.pret = true; this.moi = d.user.id; p.restent = d.guilds.length; if (!p.restent) this.libere(); p.secours = setTimeout(() => this.libere(), 4000); return; } // les serveurs arrivent un par un
    if (t === "RESUMED") { p.pret = true; p.essais = 0; return; }
    const s = this.serveurs.get(d.guild_id);
    if (t === "GUILD_CREATE") { if (d.unavailable) return; const x = { nom: d.name, salons: new Map(d.channels.filter(c => c.type === 2).map(c => [c.id, c.name])), voix: new Map(d.voice_states.filter(v => v.channel_id).map(v => [v.user_id, v.channel_id])), gens: new Map() }; for (const m of d.members) if (x.voix.has(m.user.id)) x.gens.set(m.user.id, this.personne(m)); this.serveurs.set(d.id, x); p.restent--; for (const e of this.ecoutes.values()) if (x.voix.has(e.id) || p.restent === 0) if (!e.salon) this.suivre(e); return; }
    if (t === "GUILD_DELETE") { const e = this.chez(d.id); this.serveurs.delete(d.id); if (e) this.suivre(e); return; }
    if (t === "INTERACTION_CREATE") return void this.clic(d);
    if (!s) return;
    if (t === "CHANNEL_CREATE" || t === "CHANNEL_UPDATE") { if (d.type === 2) s.salons.set(d.id, d.name); return; }
    if (t === "CHANNEL_DELETE") { s.salons.delete(d.id); return; }
    if (t === "VOICE_SERVER_UPDATE") { const e = this.chez(d.guild_id); if (e && e.voix) { e.voix.jeton = d.token; e.voix.adresse = d.endpoint; this.vocal(e); } return; } // l'accès ne va qu'à la personne qui est dans ce salon
    if (t !== "VOICE_STATE_UPDATE") return;
    const u = d.user_id, avant = s.voix.get(u); if (d.channel_id) s.voix.set(u, d.channel_id); else s.voix.delete(u); if (d.member) s.gens.set(u, this.personne(d.member)); const e = this.chez(d.guild_id);
    if (u === this.moi) {
      if (!e) { if (d.channel_id) this.sortir(d.guild_id); return; }
      if (d.channel_id === e.salon.c) { e.voix ||= {}; e.voix.session = d.session_id; this.vocal(e); }
      else if (!d.channel_id && e.voix?.session && avant === e.salon.c) { const a = e.salon; e.chasse = a.c; e.salon = null; e.voix = null; this.dire(e, { type: "raccroche" }); this.dire(e, { type: "etat", etat: "sorti" }); this.presents(e); this.clore(e, a, e.langue === "en" ? "Parlote has stopped taking notes in this channel." : "Parlote a arrêté de prendre des notes dans ce salon.").catch(() => { }); this.libere(); } // sorti par quelqu'un : il n'insiste pas
      else if (d.channel_id && d.channel_id !== e.salon.c) this.envoyer(4, { guild_id: e.salon.g, channel_id: e.salon.c, self_mute: false, self_deaf: false }); // déplacé : il reste avec la personne qu'il suit
      return;
    }
    if (this.ecoutes.has(u)) this.suivre(this.ecoutes.get(u));
    if (e && e.id !== u && (d.channel_id === e.salon.c || avant === e.salon.c)) this.presents(e);
  }
}

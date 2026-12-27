// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
// ---------- bot Discord : chaque voix arrive séparément ----------
// Le bot (écrit en Rust, dossier bot/) tourne dans un second processus de Parlote et parle par des tubes.
extern "C" int parlote_bot();
static std::mutex g_voix_m; static std::map<uint64_t,std::shared_ptr<Source>> g_voix; // une source par personne
// Deux façons : « commun », le bot de Parlote, dont la clé reste chez le gardien en ligne ; « perso », son propre bot avec sa clé.
static json g_bot={{"mode","commun"},{"cle",""},{"nom",""},{"app",""},{"serveurs",json::array()},{"gardien",""},{"jeton",""},{"compte",""},{"app_commun",""},{"accords",json::object()}}; // bot.json, clé et jeton chiffrés par Windows
static std::string g_preuve; // la connexion en cours : seule cette copie de Parlote peut la terminer
static json g_bot_vu={{"etat","arret"},{"salon",""},{"serveur",""},{"gens",json::array()},{"faute",""},{"par",""}};

static std::string cacher(const std::string& s){ DATA_BLOB a{(DWORD)s.size(),(BYTE*)s.data()},b{}; if(!CryptProtectData(&a,L"Parlote",nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&b)) return ""; DWORD n=0; CryptBinaryToStringA(b.pbData,b.cbData,CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,nullptr,&n); std::string r(n,0); CryptBinaryToStringA(b.pbData,b.cbData,CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,&r[0],&n); r.resize(n); LocalFree(b.pbData); return r; }
static std::string montrer_cle(const std::string& s){ DWORD n=0; if(s.empty()||!CryptStringToBinaryA(s.c_str(),(DWORD)s.size(),CRYPT_STRING_BASE64,nullptr,&n,nullptr,nullptr)) return ""; std::vector<BYTE> v(n); CryptStringToBinaryA(s.c_str(),(DWORD)s.size(),CRYPT_STRING_BASE64,v.data(),&n,nullptr,nullptr); DATA_BLOB a{n,v.data()},b{}; if(!CryptUnprotectData(&a,nullptr,nullptr,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&b)) return ""; std::string r((char*)b.pbData,b.cbData); SecureZeroMemory(b.pbData,b.cbData); LocalFree(b.pbData); return r; }
static void bot_sauver(){ ecrire(g_dir/L"bot.json",g_bot.dump(1,' ',false,json::error_handler_t::replace)); }
static void bot_charger(){ try{ json j=json::parse(lire_f(g_dir/L"bot.json")); for(auto&k:g_bot.items()) if(j.contains(k.key())&&j[k.key()].type()==k.value().type()) g_bot[k.key()]=j[k.key()]; if(!j.contains("mode")&&g_bot["cle"]!="") g_bot["mode"]="perso"; }catch(...){} }
static json jbot(){ std::lock_guard<std::recursive_mutex> l(g_m); json r=g_bot_vu; r["mode"]=g_bot["mode"]; r["la"]=g_bot[g_bot["mode"]=="perso"?"cle":"jeton"]!=""; r["nom"]=g_bot["nom"]; r["compte"]=g_bot["compte"]; r["serveurs"]=g_bot["serveurs"]; r["source"]=g_reg["source"]; return r; } // la clé ne sort jamais d'ici
static void dire_bot(){ emettre({{"type","bot"},{"bot",jbot()}}); }

struct Robot {
  HANDLE p=nullptr,in=nullptr,out=nullptr;
  bool ouvrir(const json& debut){
    SECURITY_ATTRIBUTES sa{sizeof sa,nullptr,TRUE}; HANDLE ir,iw,orr,ow; CreatePipe(&ir,&iw,&sa,1<<16); CreatePipe(&orr,&ow,&sa,1<<20); SetHandleInformation(iw,HANDLE_FLAG_INHERIT,0); SetHandleInformation(orr,HANDLE_FLAG_INHERIT,0);
    HANDLE lg=CreateFileW((g_dir/L"bot.txt").c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,CREATE_ALWAYS,0,nullptr);
    wchar_t exe[MAX_PATH]; GetModuleFileNameW(nullptr,exe,MAX_PATH); std::wstring cl=L"\""+std::wstring(exe)+L"\" --bot"; STARTUPINFOW si{}; si.cb=sizeof si; si.dwFlags=STARTF_USESTDHANDLES; si.hStdInput=ir; si.hStdOutput=ow; si.hStdError=lg; PROCESS_INFORMATION pi{};
    BOOL ok=CreateProcessW(nullptr,&cl[0],nullptr,nullptr,TRUE,CREATE_NO_WINDOW|CREATE_SUSPENDED,nullptr,nullptr,&si,&pi); CloseHandle(ir); CloseHandle(ow); if(lg!=INVALID_HANDLE_VALUE) CloseHandle(lg);
    if(!ok){ CloseHandle(iw); CloseHandle(orr); return false; } if(g_job) AssignProcessToJobObject(g_job,pi.hProcess); ResumeThread(pi.hThread); CloseHandle(pi.hThread); p=pi.hProcess; in=iw; out=orr; return ordre(debut);
  }
  bool ordre(const json& j){ std::string s=js(j)+"\n"; DWORD k; return in&&WriteFile(in,s.data(),(DWORD)s.size(),&k,nullptr)&&k==s.size(); }
  bool tout(void* d,size_t n){ char* c=(char*)d; while(n){ DWORD k; if(!ReadFile(out,c,(DWORD)std::min<size_t>(n,1<<16),&k,nullptr)||!k) return false; c+=k; n-=k; } return true; }
  bool trame(char& genre,std::string& d){ unsigned char h[5]; if(!tout(h,5)) return false; genre=(char)h[0]; uint32_t n; memcpy(&n,h+1,4); if(n>4u<<20) return false; d.resize(n); return tout(&d[0],n); }
  void fermer(int ms){ if(in) CloseHandle(in); in=nullptr; if(p){ if(WaitForSingleObject(p,ms)!=WAIT_OBJECT_0) TerminateProcess(p,1); CloseHandle(p); p=nullptr; } if(out) CloseHandle(out); out=nullptr; }
};

/// Une question courte au bot ou au gardien. Rend la réponse, ou {"faute":code}.
static json bot_demander(json debut){
  Robot r; json rep={{"faute","reseau"}}; if(!r.ouvrir(debut)) return {{"faute","lancement"}}; HANDLE p=r.p; std::thread garde([p]{ if(WaitForSingleObject(p,25000)==WAIT_TIMEOUT) TerminateProcess(p,1); });
  char g; std::string d; while(r.trame(g,d)) if(g=='J') try{ json j=json::parse(d); if(j.value("type","")=="erreur"){ rep={{"faute",j.value("code","reseau")}}; journal("bot : %s",j.value("texte","").c_str()); } else rep=j; }catch(...){}
  garde.join(); r.fermer(1000); return rep;
}
/// Demande à Discord à qui est cette clé et sur quels serveurs est le bot. Rend "" ou un code d'erreur.
static std::string bot_verifier(std::string cle){
  json j=bot_demander({{"cle",cle},{"verifier",true}}); std::string faute=j.value("faute",""); if(faute.empty()){ std::lock_guard<std::recursive_mutex> l(g_m); g_bot["cle"]=cacher(cle); g_bot["nom"]=j["nom"]; g_bot["app"]=j["app"]; g_bot["serveurs"]=j["serveurs"]; if(g_bot["cle"]=="") faute="windows"; bot_sauver(); }
  SecureZeroMemory(&cle[0],cle.size()); return faute;
}
/// Où est le gardien ? Rend "" ou un code d'erreur.
static std::string bot_annuaire(){ std::string u=env(L"PARLOTE_TEST_ANNUAIRE"); json j=bot_demander({{"annuaire",u.empty()?"https://rahwo2.github.io/parlote/gardien.json":u}}); std::string f=j.value("faute",""); if(!f.empty()) return f; std::lock_guard<std::recursive_mutex> l(g_m); g_bot["gardien"]=j["gardien"]; bot_sauver(); return ""; }
static std::string sha256(const std::string& t){ unsigned char d[32]; BCRYPT_ALG_HANDLE a; if(BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0)) return ""; BCryptHash(a,nullptr,0,(PUCHAR)t.data(),(ULONG)t.size(),d,32); BCryptCloseAlgorithmProvider(a,0); char s[65]; for(int i=0;i<32;i++) snprintf(s+2*i,3,"%02x",d[i]); return s; }
/// « Se connecter avec Discord » : ouvre le navigateur, qui reviendra sur /connexion.
static std::string bot_connecter(int port){
  std::string f=bot_annuaire(); if(!f.empty()) return f; unsigned char b[32]; BCryptGenRandom(nullptr,b,32,BCRYPT_USE_SYSTEM_PREFERRED_RNG); char h[65]; for(int i=0;i<32;i++) snprintf(h+2*i,3,"%02x",b[i]);
  std::string u; { std::lock_guard<std::recursive_mutex> l(g_m); g_preuve=h; u=g_bot["gardien"].get<std::string>()+"/connexion?port="+std::to_string(port)+"&defi="+sha256(h); } if(!env(L"PARLOTE_TEST_ANNUAIRE").empty()) journal("ouvre %s",u.c_str()); else ShellExecuteW(nullptr,L"open",w16(u).c_str(),nullptr,nullptr,SW_SHOWNORMAL); return "";
}
static bool bot_retour(const std::string& code){
  json q; { std::lock_guard<std::recursive_mutex> l(g_m); if(g_preuve.empty()&&g_bot["mode"]=="commun"&&g_bot["jeton"]!="") return true; /* page rechargée après une connexion réussie */ if(g_preuve.empty()||code.size()!=64||code.find_first_not_of("0123456789abcdef")!=std::string::npos) return false; q={{"gardien",g_bot["gardien"]},{"code",code},{"preuve",g_preuve}}; }
  json j=bot_demander(q); if(j.contains("faute")||j.value("jeton","").size()!=64) return false;
  std::lock_guard<std::recursive_mutex> l(g_m); g_preuve.clear(); g_bot["jeton"]=cacher(j["jeton"]); g_bot["compte"]=j.value("nom",""); g_bot["app_commun"]=j.value("app",""); g_bot["mode"]="commun"; bot_sauver(); g_reg["source"]="bot"; ecrire(g_dir/L"reglages.json",g_reg.dump(1,' ',false,json::error_handler_t::replace)); return true;
}
static void bot_oublier(){ json q; { std::lock_guard<std::recursive_mutex> l(g_m); if(g_bot["mode"]=="commun"&&g_bot["jeton"]!="") q={{"gardien",g_bot["gardien"]},{"jeton",montrer_cle(g_bot["jeton"])},{"oublier",true}}; } if(!q.is_null()) bot_demander(q);
  std::lock_guard<std::recursive_mutex> l(g_m); if(g_bot["mode"]=="commun") g_bot["jeton"]=g_bot["compte"]=""; else { g_bot["cle"]=g_bot["nom"]=g_bot["app"]=""; g_bot["serveurs"]=json::array(); g_bot["mode"]="commun"; } bot_sauver(); if(g_reg["source"]=="bot"&&!jbot()["la"]){ g_reg["source"]="discord"; ecrire(g_dir/L"reglages.json",g_reg.dump(1,' ',false,json::error_handler_t::replace)); } }

static std::thread g_bot_fil; static std::atomic<bool> g_bot_actif{false}; static std::mutex g_bot_m; static Robot* g_bot_robot=nullptr;
static void bot_etat(const std::string& e,const std::string& faute=""){ { std::lock_guard<std::recursive_mutex> l(g_m); g_bot_vu["etat"]=e; g_bot_vu["faute"]=faute; } journal("bot : %s %s",e.c_str(),faute.c_str()); dire_bot(); }
static void bot_son(uint64_t id,const int16_t* s,size_t n){
  std::shared_ptr<Source> v; { std::lock_guard<std::mutex> l(g_voix_m); auto i=g_voix.find(id); if(i!=g_voix.end()) v=i->second; }
  if(!v){ v=std::make_shared<Source>(); v->uid=id; v->moi=false; v->nom="Ami"; { std::lock_guard<std::recursive_mutex> l(g_m); for(auto&g:g_bot_vu["gens"]) if(g.value("id","")==std::to_string(id)){ v->moi=g.value("moi",false); v->nom=g.value("nom","Ami"); } } v->vad=ouvrir_vad(); std::lock_guard<std::mutex> l(g_voix_m); g_voix[id]=v; }
  v->pousser(s,n);
}
static void bot_boucle(){
  int echecs=0; while(g_bot_actif&&!g_fin){
    json debut; { std::lock_guard<std::recursive_mutex> l(g_m); json a=json::array(); for(auto&k:g_bot["accords"].items()) a.push_back(k.key()); if(g_bot["mode"]=="perso") debut={{"cle",montrer_cle(g_bot["cle"])},{"accords",a}}; else debut={{"gardien",g_bot["gardien"]},{"jeton",montrer_cle(g_bot["jeton"])},{"accords",a}}; debut["langue"]=langue_ui(); json t=json::array(); for(auto x:{"J’accepte","Ne pas me noter","Parlote prend des notes de cet appel pour {0}.","Ta voix devient du texte sur son PC. Le son n’est jamais enregistré. Le texte est ensuite trié par Claude, une IA.","Seuls ceux qui cliquent sur « J’accepte » sont notés. Tu peux changer d’avis quand tu veux.","Notés : {0}","Pas notés : {0}","Parlote a arrêté de prendre des notes."}) t.push_back(tr(x,"{0}")); debut["textes"]=t; }
    Robot r; std::string faute; int64_t t0=maintenant(); bot_etat("connexion"); bool lance=r.ouvrir(debut); { std::lock_guard<std::mutex> l(g_bot_m); g_bot_robot=lance?&r:nullptr; if(!g_bot_actif&&lance) r.ordre({{"ordre","quitter"}}); }
    char g; std::string d; while(lance&&r.trame(g,d)){
      if(g=='A'){ if(d.size()>10&&g_ecoute){ uint64_t id; memcpy(&id,d.data(),8); bot_son(id,(const int16_t*)(d.data()+8),(d.size()-8)/2); } continue; }
      try{ json j=json::parse(d); std::string t=j.value("type","");
        if(t=="etat"){ std::string e=j["etat"]; if(e=="entree"){ std::lock_guard<std::recursive_mutex> l(g_m); g_bot_vu["salon"]=j["salon"]; g_bot_vu["serveur"]=j["serveur"]; } if(e=="pris"){ std::lock_guard<std::recursive_mutex> l(g_m); g_bot_vu["par"]=j.value("par",""); } bot_etat(e=="entree"?"connexion":e); }
        else if(t=="moi"){ std::lock_guard<std::recursive_mutex> l(g_m); if(g_bot["nom"]!=j["nom"]||g_bot["serveurs"]!=j["serveurs"]){ g_bot["nom"]=j["nom"]; g_bot["serveurs"]=j["serveurs"]; bot_sauver(); } }
        else if(t=="gens"){ { std::lock_guard<std::recursive_mutex> l(g_m); g_bot_vu["gens"]=j["liste"]; } { std::lock_guard<std::mutex> l(g_voix_m); for(auto&x:j["liste"]){ auto i=g_voix.find(std::stoull(x["id"].get<std::string>())); if(i!=g_voix.end()){ std::lock_guard<std::mutex> k(i->second->m); i->second->nom=x["nom"]; i->second->moi=x.value("moi",false); } } } dire_bot(); }
        else if(t=="accord"){ std::lock_guard<std::recursive_mutex> l(g_m); std::string i=j["id"]; if(j.value("oui",false)) g_bot["accords"][i]=j["nom"]; else g_bot["accords"].erase(i); bot_sauver(); }
        else if(t=="erreur"){ std::string c=j.value("code",""); journal("bot, %s : %s",c.c_str(),j.value("texte","").c_str()); if(c=="message"||c=="salon"){ bot_etat(c=="salon"?"attente":"ecoute",c); } else faute=c; }
        else if(t=="coupure") journal("bot, coupure : %s",j.value("texte","").c_str());
      }catch(...){} }
    { std::lock_guard<std::mutex> l(g_bot_m); g_bot_robot=nullptr; } r.fermer(1500); { std::lock_guard<std::recursive_mutex> l(g_m); g_bot_vu["gens"]=json::array(); }
    if(!g_bot_actif||g_fin) break; if(faute=="connexion"){ std::lock_guard<std::recursive_mutex> l(g_m); g_bot["jeton"]=""; bot_sauver(); }
    for(auto x:{"cle","connexion","ailleurs","plein","cle_gardien"}) if(faute==x){ bot_etat("erreur",faute); return; } if(faute=="gardien") bot_annuaire(); // le gardien a peut-être déménagé
    if(maintenant()-t0>60000) echecs=0; if(++echecs>8){ bot_etat("erreur",faute.empty()?"arret":faute); return; } bot_etat("coupure",faute); for(int i=0;i<std::min(echecs*20,150)&&g_bot_actif&&!g_fin;i++) Sleep(100);
  } bot_etat("arret");
}
static void bot_finir(){ g_bot_actif=false; { std::lock_guard<std::mutex> l(g_bot_m); if(g_bot_robot) g_bot_robot->ordre({{"ordre","quitter"}}); } if(g_bot_fil.joinable()) g_bot_fil.join(); }
static void bot_lancer(){ bot_finir(); { std::lock_guard<std::mutex> l(g_voix_m); g_voix.clear(); } g_bot_actif=true; g_bot_fil=std::thread(bot_boucle); }

// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
#include <winsock2.h>
#include <ws2tcpip.h>
#include "httplib.h"
#include <windows.h>
#include <shlobj.h>
#include <shellapi.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <wincrypt.h>
#include <cstdarg>
#include <cmath>
#include <deque>
#include <set>
#include <map>
#include <unordered_map>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "json.hpp"
#include "whisper.h"
#include "audio.h"
#include "util.h"
using json=nlohmann::json; namespace fs=std::filesystem;
extern const unsigned char g_page[], g_langues[]; extern const size_t g_page_n, g_langues_n;
extern const unsigned char g_vad[]; extern const size_t g_vad_n;
int moteur_main(const std::string&,bool);

static const wchar_t* MODELE_NOM=L"ggml-large-v3-turbo-q5_0.bin";
static const wchar_t* MODELE_HOTE=L"huggingface.co";
static const wchar_t* MODELE_CHEMIN=L"/ggerganov/whisper.cpp/resolve/main/ggml-large-v3-turbo-q5_0.bin";
static const char* MODELE_SHA1="e050f7970618a659205450ad97eb95a18d69c9ee";

// ---------- outils ----------
std::string u8(const wchar_t* w){ if(!w) return {}; int n=WideCharToMultiByte(CP_UTF8,0,w,-1,nullptr,0,nullptr,nullptr); std::string s(n>0?n-1:0,0); if(n>1) WideCharToMultiByte(CP_UTF8,0,w,-1,&s[0],n,nullptr,nullptr); return s; }
std::wstring w16(const std::string& s){ int n=MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),nullptr,0); std::wstring w(n,0); if(n) MultiByteToWideChar(CP_UTF8,0,s.c_str(),(int)s.size(),&w[0],n); return w; }
static fs::path g_dir, g_docs;
// Jamais de detach() : avec winpthreads, un fil détaché qui finit vite peut emporter le suivant. Celui-ci reste, le processus s'arrête sans l'attendre.
template<class F> static void lancer(F f){ new std::thread(std::move(f)); }
void journal(const char* f,...){
  static std::mutex m; std::lock_guard<std::mutex> l(m); char b[1024]; va_list a; va_start(a,f); vsnprintf(b,sizeof b,f,a); va_end(a);
  SYSTEMTIME t; GetLocalTime(&t); FILE* o=_wfopen((g_dir/L"journal.txt").c_str(),L"a"); if(o){ fprintf(o,"%04d-%02d-%02d %02d:%02d:%02d  %s\n",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,b); fclose(o); }
}
static int64_t maintenant(){ FILETIME f; GetSystemTimeAsFileTime(&f); return (int64_t)((((uint64_t)f.dwHighDateTime<<32)|f.dwLowDateTime)/10000-11644473600000ULL); }
static SYSTEMTIME locale(int64_t ms){ uint64_t v=(uint64_t)(ms+11644473600000LL)*10000; FILETIME f{(DWORD)v,(DWORD)(v>>32)}; SYSTEMTIME u,l; FileTimeToSystemTime(&f,&u); SystemTimeToTzSpecificLocalTime(nullptr,&u,&l); return l; }
static std::string date_txt(int64_t ms,const char* f){ SYSTEMTIME t=locale(ms); char b[80]; snprintf(b,sizeof b,f,t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute); return b; }
static std::string env(const wchar_t* n){ wchar_t b[2048]; DWORD k=GetEnvironmentVariableW(n,b,2048); return k&&k<2048?u8(b):""; }
static std::string dossier(REFKNOWNFOLDERID id){ PWSTR p=nullptr; std::string r; if(SUCCEEDED(SHGetKnownFolderPath(id,0,nullptr,&p))) r=u8(p); CoTaskMemFree(p); return r; }
static void ecrire(const fs::path& p,const std::string& s){ fs::path t=p; t+=L".tmp"; { std::ofstream o(t,std::ios::binary); o<<s; if(!o) { journal("ecriture impossible"); return; } } MoveFileExW(t.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH); }
static std::string lire_f(const fs::path& p){ std::ifstream i(p,std::ios::binary); std::stringstream s; s<<i.rdbuf(); return s.str(); }
static std::string js(const json& j){ return j.dump(-1,' ',false,json::error_handler_t::replace); }

// ---------- évènements vers la page ----------
static std::mutex ev_m; static std::condition_variable ev_cv; static std::deque<std::pair<uint64_t,std::string>> ev_q; static uint64_t ev_n=0; static std::atomic<int> g_clients{0}; static std::atomic<bool> g_vu{false}, g_fin{false};
static void emettre(const json& j){ { std::lock_guard<std::mutex> l(ev_m); ev_q.emplace_back(++ev_n,js(j)); if(ev_q.size()>800) ev_q.pop_front(); } ev_cv.notify_all(); }

// ---------- conversations ----------
struct Ligne { int id=0; int64_t t=0; int ms=0; std::string qui,nom,langue,texte; bool garde=false; }; // nom : le pseudo, quand le bot sépare les voix
struct Conv { std::string id,titre; int64_t debut=0,fin=0; std::vector<Ligne> l; json tri; };
static json jl(const Ligne& x){ json j={{"id",x.id},{"t",x.t},{"ms",x.ms},{"qui",x.qui},{"langue",x.langue},{"texte",x.texte},{"garde",x.garde}}; if(!x.nom.empty()) j["nom"]=x.nom; return j; }
static json jc(const Conv& c,bool tout){ json r={{"id",c.id},{"titre",c.titre},{"debut",c.debut},{"fin",c.fin},{"nb",c.l.size()}}; if(tout){ r["tri"]=c.tri; r["lignes"]=json::array(); for(auto&x:c.l) r["lignes"].push_back(jl(x)); } return r; }
static std::recursive_mutex g_m; static std::map<std::string,Conv> g_convs; static std::string g_active; static int64_t g_marque=0;
static json g_reg={{"source","discord"},{"micro",""},{"langues",""},{"vocabulaire",""},{"projet",""},{"langue_prompt",""},{"tri","auto"},{"mon_nom","Moi"},{"interface",""}};
// ---------- langues de l'appli : langues/*.txt, une ligne par texte, dans l'ordre du français ----------
static std::map<std::string,std::vector<std::string>> g_txt; static std::unordered_map<std::string,size_t> g_txt_fr;
static void lire_langues(){ std::string l,c; std::istringstream i(std::string((const char*)g_langues,g_langues_n)); while(std::getline(i,l)){ if(!l.empty()&&l[0]=='@') c=l.substr(1); else g_txt[c].push_back(l); } auto& f=g_txt["fr"]; for(size_t k=0;k<f.size();k++) g_txt_fr.emplace(f[k],k); }
static std::string langue_pc(){ wchar_t w[LOCALE_NAME_MAX_LENGTH]; if(!LCIDToLocaleName(GetUserDefaultUILanguage(),w,LOCALE_NAME_MAX_LENGTH,0)) return "en"; std::string t=env(L"PARLOTE_TEST_PC"); return t.empty()?u8(w):t; } // fr-FR, pt-BR...
static std::string langue_appli(const std::string& pc){ if(g_txt.count(pc)) return pc; std::string b=pc.substr(0,pc.find('-')); if(b=="zh") return pc.find("TW")!=std::string::npos||pc.find("HK")!=std::string::npos||pc.find("MO")!=std::string::npos||pc.find("Hant")!=std::string::npos?"zh-TW":"zh-CN"; if(b=="pt") b="pt-BR"; if(b=="no"||b=="nn") b="nb"; if(b=="bs") b="hr"; if(b=="ca"||b=="gl") b="es"; return g_txt.count(b)?b:"en"; }
static std::string langue_voix(const std::string& pc){ std::string b=pc.substr(0,pc.find('-')); if(b=="nb") b="no"; if(b=="fil") b="tl"; if(b=="jv") b="jw"; return whisper_lang_id(b.c_str())>=0?b:"en"; }
static std::string langue_ui(){ std::lock_guard<std::recursive_mutex> l(g_m); std::string i=g_reg["interface"]; if(!g_txt.count(i)){ i=langue_appli(langue_pc()); g_reg["interface"]=i; } return i; } // sans choix, la langue de Windows
/// Le texte français donné, dans la langue de l'appli. {0} est remplacé par « a ».
static std::string tr(const char* f,const std::string& a=""){ auto k=g_txt_fr.find(f); auto& t=g_txt[langue_ui()]; std::string s=k!=g_txt_fr.end()&&k->second<t.size()?t[k->second]:f; size_t p=s.find("{0}"); if(p!=std::string::npos) s.replace(p,3,a); return s; }
static std::string page_langue(){ std::string l=langue_ui(), o; auto& t=g_txt[l]; const char* p=(const char*)g_page; const char* z=p+g_page_n; o.reserve(g_page_n+40000);
  while(p<z){ const char* q=(const char*)memchr(p,1,z-p); if(!q){ o.append(p,z); break; } o.append(p,q); const char* e=(const char*)memchr(q,2,z-q); std::string k(q+1,e); if(k=="L") o+=l; else if(k=="D") o+=l=="ar"||l=="he"?"rtl":"ltr"; else { size_t n=(size_t)atoi(k.c_str()); if(n<t.size()) o+=t[n]; } p=e+1; } return o; }
static json langues_voix(){ json a=json::array(); for(int i=0;i<=whisper_lang_max_id();i++) a.push_back(whisper_lang_str(i)); return a; }

static bool id_ok(const std::string& s){ if(s.empty()||s.size()>40) return false; for(char c:s) if(!isalnum((unsigned char)c)&&c!='-') return false; return true; }
static void sauver(const Conv& c){
  ecrire(g_dir/L"conversations"/w16(c.id+".json"),js(jc(c,true)));
  std::ostringstream m; std::string nom=g_reg.value("mon_nom","Moi"); if(nom.empty()||nom=="Moi"||nom=="Me") nom=tr("Moi"); m<<"# "<<(c.titre.empty()?tr("Conversation du {0}",date_txt(c.debut,"%04d-%02d-%02d, %02d:%02d")):c.titre)<<"\n\n";
  try{ json tri=c.tri; if(tri.is_object()&&!tri["projets"].empty()){ m<<"## "<<tr("Idées triées")<<"\n\n"; for(auto&p:tri["projets"]){ std::string n=p.value("nom",""); m<<"### "<<(n.empty()?tr("Projet à préciser"):n)<<"\n\n"; auto une=[&](json& i){ std::string st=i.value("statut",""); bool fait=i.contains("faite"); m<<"- "<<(fait?"~~":"")<<"**"<<i.value("titre","")<<"**"<<(fait?"~~":"")<<(st=="a_decider"?" ("+tr("à décider")+")":st=="ecartee"?" ("+tr("écartée")+")":"")<<(langue_ui()=="fr"?" : ":": ")<<i.value("detail","")<<"\n"; for(auto&k:i["points"]) if(k.is_string()) m<<"  - "<<k.get<std::string>()<<"\n"; for(auto&k:i["questions"]) if(k.is_string()) m<<"  - "<<tr("À décider : {0}",k.get<std::string>())<<"\n"; }; if(p.contains("themes")) for(auto&t:p["themes"]){ std::string h=t.value("nom",""); if(!h.empty()) m<<"#### "<<h<<"\n\n"; for(auto&i:t["idees"]) une(i); m<<"\n"; } else for(auto&i:p["idees"]) une(i); m<<"\n"; } m<<"## "<<tr("Conversation")<<"\n\n"; } }catch(...){}
  std::string q; for(auto&x:c.l){ std::string k=x.qui+x.nom; if(k!=q){ m<<(q.empty()?"":"\n")<<"**"<<(x.qui=="moi"?nom:x.nom.empty()?tr("Amis"):x.nom)<<"**\n\n"; q=k; } SYSTEMTIME t=locale(x.t); char h[16]; snprintf(h,16,"%02d:%02d",t.wHour,t.wMinute); m<<"- "<<h<<"  "<<(x.garde?"==":"")<<x.texte<<(x.garde?"==":"")<<"\n"; }
  if(!c.l.empty()) ecrire(g_docs/w16("Conversation "+date_txt(c.debut,"%04d-%02d-%02d %02dh%02d")+".md"),m.str());
}
static void charger(){
  std::error_code e; for(auto& f:fs::directory_iterator(g_dir/L"conversations",e)){ if(f.path().extension()!=L".json") continue;
    try{ json j=json::parse(lire_f(f.path())); Conv c; c.id=j["id"]; if(!id_ok(c.id)) continue; c.titre=j.value("titre",""); c.debut=j["debut"]; c.fin=j.value("fin",(int64_t)0);
      for(auto&x:j["lignes"]){ Ligne l; l.id=x["id"]; l.t=x["t"]; l.ms=x.value("ms",0); l.qui=x["qui"]; l.nom=x.value("nom",""); l.langue=x.value("langue","fr"); l.texte=x["texte"]; l.garde=x.value("garde",false); c.l.push_back(l); }
      if(j.contains("tri")&&j["tri"].is_object()) c.tri=j["tri"];
      if(!c.fin) c.fin=c.l.empty()?c.debut:c.l.back().t+c.l.back().ms; g_convs[c.id]=c;
    }catch(...){ journal("conversation illisible ignoree"); } }
  try{ json r=json::parse(lire_f(g_dir/L"reglages.json")); for(auto& k:g_reg.items()) if(r.contains(k.key())&&r[k.key()].type()==k.value().type()) g_reg[k.key()]=r[k.key()];
    if(g_reg["vocabulaire"]=="Claude Code, prompt, GitHub, Supabase, Ambumaps, interface, bug, API, front-end, back-end, commit") g_reg["vocabulaire"]=""; // liste d’exemple des premières versions : la case est vide désormais
    if(!r.contains("langues")&&r.contains("langue")){ std::string v=r["langue"]; g_reg["langues"]=v=="fr"||v=="en"?v:std::string("fr,en"); } // réglage des premières versions
  }catch(...){}
  std::string pc=langue_pc(), v=langue_voix(pc); if(g_reg["langues"]=="") g_reg["langues"]=v=="en"?std::string("en"):v+",en"; // premier lancement : la langue du PC, et l'anglais
  std::string i=langue_ui(); if(g_reg["langue_prompt"]=="") g_reg["langue_prompt"]=i;
}

// ---------- modèle ----------
static std::atomic<bool> g_dl{false}, g_dl_stop{false}; static std::atomic<int64_t> g_dl_recu{0}, g_dl_total{574041195}; static std::string g_dl_err;
static fs::path modele(){ std::string e=env(L"PARLOTE_MODELE"); return e.empty()?g_dir/L"modeles"/MODELE_NOM:fs::path(w16(e)); }
static bool modele_la(){ std::error_code e; return fs::exists(modele(),e); }
static std::string sha1(const fs::path& p){
  BCRYPT_ALG_HANDLE a; BCRYPT_HASH_HANDLE h; if(BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA1_ALGORITHM,nullptr,0)) return ""; BCryptCreateHash(a,&h,nullptr,0,nullptr,0,0);
  FILE* f=_wfopen(p.c_str(),L"rb"); std::vector<unsigned char> b(1<<20); size_t n; if(f){ while((n=fread(b.data(),1,b.size(),f))>0) BCryptHashData(h,b.data(),(ULONG)n,0); fclose(f); }
  unsigned char d[20]; BCryptFinishHash(h,d,20,0); BCryptDestroyHash(h); BCryptCloseAlgorithmProvider(a,0); char s[41]; for(int i=0;i<20;i++) snprintf(s+2*i,3,"%02x",d[i]); return s;
}
static json jmod(){ std::lock_guard<std::recursive_mutex> l(g_m); return {{"present",modele_la()},{"en_cours",g_dl.load()},{"recu",g_dl_recu.load()},{"total",g_dl_total.load()},{"erreur",g_dl_err}}; }
static void telecharger(){
  auto fini=[&](const std::string& e){ { std::lock_guard<std::recursive_mutex> l(g_m); g_dl_err=e; } g_dl=false; if(!e.empty()) journal("telechargement : %s",e.c_str()); emettre({{"type","modele"},{"modele",jmod()}}); };
  fs::path fin=modele(), part=fin; part+=L".part"; std::error_code ec; fs::create_directories(fin.parent_path(),ec);
  int64_t deja=fs::exists(part,ec)?(int64_t)fs::file_size(part,ec):0; std::string err;
  HINTERNET s=WinHttpOpen(L"Parlote/1.0",WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,nullptr,nullptr,0);
  std::string essai=env(L"PARLOTE_TEST_DL"); bool local=!essai.empty(); // essais : serveur http de ce PC
  HINTERNET c=s?(local?WinHttpConnect(s,L"127.0.0.1",(INTERNET_PORT)atoi(essai.c_str()),0):WinHttpConnect(s,MODELE_HOTE,INTERNET_DEFAULT_HTTPS_PORT,0)):nullptr;
  HINTERNET r=c?WinHttpOpenRequest(c,L"GET",MODELE_CHEMIN,nullptr,nullptr,nullptr,local?0:WINHTTP_FLAG_SECURE):nullptr;
  std::wstring h=deja?L"Range: bytes="+std::to_wstring(deja)+L"-":L"";
  if(r&&WinHttpSendRequest(r,h.empty()?nullptr:h.c_str(),(DWORD)-1,nullptr,0,0,0)&&WinHttpReceiveResponse(r,nullptr)){
    DWORD code=0,n=sizeof code; WinHttpQueryHeaders(r,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&code,&n,nullptr);
    if(code==200) deja=0;
    if(code==200||code==206){
      wchar_t lb[32]; n=sizeof lb; if(WinHttpQueryHeaders(r,WINHTTP_QUERY_CONTENT_LENGTH,nullptr,lb,&n,nullptr)) g_dl_total=deja+_wtoi64(lb);
      FILE* o=_wfopen(part.c_str(),deja?L"ab":L"wb"); g_dl_recu=deja; std::vector<char> b(1<<18); int64_t vu=0;
      if(!o) err=tr("Impossible d’écrire le modèle sur le disque.");
      while(o&&!g_dl_stop){ DWORD k=0; if(!WinHttpReadData(r,b.data(),(DWORD)b.size(),&k)){ err=tr("La connexion a été coupée. Relance : le téléchargement reprendra où il en était."); break; } if(!k) break;
        if(fwrite(b.data(),1,k,o)!=k){ err=tr("Le disque est plein : il faut environ 600 Mo libres."); break; } g_dl_recu+=k;
        if(g_dl_recu-vu>2000000){ vu=g_dl_recu; emettre({{"type","modele"},{"modele",jmod()}}); } }
      if(o) fclose(o);
      if(err.empty()&&!g_dl_stop&&g_dl_recu<g_dl_total) err=tr("La connexion a été coupée. Relance : le téléchargement reprendra où il en était.");
    } else if(code==416){} else err=tr("Hugging Face a répondu {0}. Réessaie dans quelques minutes.",std::to_string(code));
  } else err=tr("Impossible de joindre huggingface.co. Vérifie la connexion Internet.");
  if(r) WinHttpCloseHandle(r); if(c) WinHttpCloseHandle(c); if(s) WinHttpCloseHandle(s);
  if(g_dl_stop) return fini("");
  if(err.empty()){ std::string attendu=local?env(L"PARLOTE_TEST_SHA"):std::string(MODELE_SHA1); if(sha1(part)==attendu) MoveFileExW(part.c_str(),fin.c_str(),MOVEFILE_REPLACE_EXISTING); else { fs::remove(part,ec); err=tr("Le fichier reçu est abîmé et a été effacé. Relance le téléchargement."); } }
  fini(err);
}

// ---------- moteur (processus enfant) ----------
struct Travail { int64_t t; int ms; bool moi; std::vector<int16_t> s; std::string nom; uint64_t uid=0; };
static std::mutex tr_m; static std::condition_variable tr_cv; static std::deque<Travail> tr_q; static std::atomic<bool> tr_occupe{false};
static std::string g_moteur="arret"; static bool g_gpu=false, g_force_cpu=false; static HANDLE g_job=nullptr;
static void dire_moteur(const std::string& e){ { std::lock_guard<std::recursive_mutex> l(g_m); g_moteur=e; } emettre({{"type","moteur"},{"etat",e},{"gpu",g_gpu},{"cpu_force",g_force_cpu}}); }
struct Enfant {
  HANDLE p=nullptr,in=nullptr,out=nullptr; std::string reste;
  bool vivant(){ return p&&WaitForSingleObject(p,0)==WAIT_TIMEOUT; }
  void fermer(){ if(in) CloseHandle(in); if(p){ if(WaitForSingleObject(p,1500)!=WAIT_OBJECT_0) TerminateProcess(p,1); CloseHandle(p); } if(out) CloseHandle(out); p=in=out=nullptr; reste.clear(); }
  bool ouvrir(bool cpu){
    SECURITY_ATTRIBUTES sa{sizeof sa,nullptr,TRUE}; HANDLE ir,iw,orr,ow; CreatePipe(&ir,&iw,&sa,1<<20); CreatePipe(&orr,&ow,&sa,0); SetHandleInformation(iw,HANDLE_FLAG_INHERIT,0); SetHandleInformation(orr,HANDLE_FLAG_INHERIT,0);
    HANDLE lg=CreateFileW((g_dir/L"moteur.txt").c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,CREATE_ALWAYS,0,nullptr);
    wchar_t exe[MAX_PATH]; GetModuleFileNameW(nullptr,exe,MAX_PATH); std::wstring cl=L"\""+std::wstring(exe)+L"\" --moteur \""+modele().wstring()+L"\""+(cpu?L" --cpu":L"");
    STARTUPINFOW si{}; si.cb=sizeof si; si.dwFlags=STARTF_USESTDHANDLES; si.hStdInput=ir; si.hStdOutput=ow; si.hStdError=lg; PROCESS_INFORMATION pi{};
    SetEnvironmentVariableW(L"GGML_DISABLE_VULKAN",cpu?L"1":nullptr);
    BOOL ok=CreateProcessW(nullptr,&cl[0],nullptr,nullptr,TRUE,CREATE_NO_WINDOW|BELOW_NORMAL_PRIORITY_CLASS|CREATE_SUSPENDED,nullptr,nullptr,&si,&pi);
    SetEnvironmentVariableW(L"GGML_DISABLE_VULKAN",L"1");
    CloseHandle(ir); CloseHandle(ow); if(lg!=INVALID_HANDLE_VALUE) CloseHandle(lg);
    if(!ok){ CloseHandle(iw); CloseHandle(orr); return false; }
    if(g_job) AssignProcessToJobObject(g_job,pi.hProcess); ResumeThread(pi.hThread); CloseHandle(pi.hThread); p=pi.hProcess; in=iw; out=orr; return true;
  }
  bool ecrire(const void* d,size_t n){ const char* c=(const char*)d; while(n){ DWORD k; if(!WriteFile(in,c,(DWORD)std::min<size_t>(n,1<<16),&k,nullptr)||!k) return false; c+=k; n-=k; } return true; }
  bool ligne(std::string& l,int ms){ // attend une ligne complète, sinon faux
    int64_t lim=maintenant()+ms;
    while(true){ size_t i=reste.find('\n'); if(i!=std::string::npos){ l=reste.substr(0,i); reste.erase(0,i+1); return true; }
      DWORD dispo=0; if(!PeekNamedPipe(out,nullptr,0,nullptr,&dispo,nullptr)) return false;
      if(dispo){ char b[4096]; DWORD k; if(!ReadFile(out,b,std::min<DWORD>(dispo,4096),&k,nullptr)) return false; reste.append(b,k); continue; }
      if(!vivant()||maintenant()>lim||g_fin) return false; Sleep(15); } }
};

static std::string simple(const std::string& s){ // minuscules, sans accents ni ponctuation
  std::wstring w=w16(s); if(w.empty()) return ""; int n=NormalizeString(NormalizationKD,w.c_str(),(int)w.size(),nullptr,0); std::wstring d(n>0?n:0,0); n=NormalizeString(NormalizationKD,w.c_str(),(int)w.size(),&d[0],(int)d.size()); if(n>0) d.resize(n); else d=w;
  std::string r; for(wchar_t c:d){ if(c>=0x300&&c<0x370) continue; if(c==L'\''||c==0x2019) c=' '; if(c<128&&isalnum((int)c)) r+=(char)tolower((int)c); else if(!r.empty()&&r.back()!=' ') r+=' '; } while(!r.empty()&&r.back()==' ') r.pop_back(); return r;
}
static bool invente(const std::string& t,double vide,double score,int ms){ // phrases que Whisper imagine quand personne ne parle
  std::string s=simple(t); if(s.empty()) return true;
  static const char* dedans[]={"amara org","sous titrage","sous titres realises","sous titres par","abonnez vous a la chaine","n oubliez pas de vous abonner","merci d avoir regarde","thanks for watching","thank you for watching","please subscribe","subtitles by"};
  for(auto d:dedans) if(s.find(d)!=std::string::npos) return true;
  if(vide>0.8&&score<-0.45) return true; if(ms<700&&score<-1.0) return true;
  if(s.rfind("on parle de claude code",0)==0||s.rfind("we are talking about claude code",0)==0) return true;
  std::istringstream i(s); std::string m,p; int k=0; while(i>>m){ k=m==p?k+1:1; p=m; if(k>=7) return true; } return false;
}
static double ressemble(const std::string& a,const std::string& b){ std::multiset<std::string> A,B; std::string m; { std::istringstream i(simple(a)); while(i>>m) A.insert(m); } { std::istringstream i(simple(b)); while(i>>m) B.insert(m); } if(A.empty()||B.empty()) return 0; int c=0; for(auto&x:A){ auto f=B.find(x); if(f!=B.end()){ c++; B.erase(f); } } return (double)c/A.size(); }

static void ajouter_ligne(const Travail& w,const std::string& texte,const std::string& lang){
  std::lock_guard<std::recursive_mutex> l(g_m); auto it=g_convs.find(g_active); if(it==g_convs.end()) return; Conv& c=it->second;
  Ligne x; x.t=w.t; x.ms=w.ms; x.qui=w.moi?"moi":"amis"; x.nom=w.nom; x.langue=lang; x.texte=texte; for(auto&y:c.l) x.id=std::max(x.id,y.id); x.id++;
  // sans casque, le micro reprend la voix des amis : on ne garde pas la phrase en double
  if(!w.uid) for(size_t i=0;i<c.l.size();){ auto&y=c.l[i]; bool croise=y.qui!=x.qui&&y.t<x.t+x.ms+1500&&x.t<y.t+y.ms+1500;
    if(croise){ const std::string& moi=w.moi?x.texte:y.texte; const std::string& eux=w.moi?y.texte:x.texte; if(std::count(moi.begin(),moi.end(),' ')>=2&&ressemble(moi,eux)>0.65){ if(w.moi) return; emettre({{"type","sup"},{"id",y.id}}); c.l.erase(c.l.begin()+i); continue; } } i++; }
  x.garde=g_marque&&x.t+x.ms>=g_marque-60000&&x.t<=g_marque+3000;
  auto p=std::upper_bound(c.l.begin(),c.l.end(),x,[](const Ligne&a,const Ligne&b){return a.t<b.t;}); c.l.insert(p,x); sauver(c); emettre({{"type","ligne"},{"conv",c.id},{"ligne",jl(x)}});
}

static void fil_moteur(){
  Enfant e; uint32_t num=0; std::map<uint64_t,std::string> der; int echecs=0;
  auto demarrer=[&]()->bool{ dire_moteur("charge"); for(int essai=0;essai<2&&!g_fin;essai++){ bool cpu=g_force_cpu; std::string l; if(e.ouvrir(cpu)&&e.ligne(l,180000)){ try{ json j=json::parse(l); if(j.value("etat","")=="pret"){ g_gpu=j.value("gpu",false); journal("moteur pret, gpu=%d",(int)g_gpu); dire_moteur("pret"); return true; } }catch(...){} } e.fermer(); if(g_fin) return false; journal("moteur : echec (cpu=%d)",(int)cpu); if(cpu) break; g_force_cpu=true; } dire_moteur("erreur"); return false; };
  while(!g_fin){
    bool actif; { std::lock_guard<std::recursive_mutex> l(g_m); actif=!g_active.empty(); }
    Travail w; bool a=false; { std::unique_lock<std::mutex> l(tr_m); tr_cv.wait_for(l,std::chrono::milliseconds(200)); if(!tr_q.empty()&&(e.p||actif)){ if(e.p){ w=std::move(tr_q.front()); tr_q.pop_front(); a=true; tr_occupe=true; } } }
    if(!e.p&&actif&&modele_la()&&echecs<3){ if(!demarrer()) { echecs++; for(int i=0;i<20&&!g_fin;i++) Sleep(100); } else echecs=0; continue; }
    if(!a){ if(e.p&&!actif){ std::lock_guard<std::mutex> l(tr_m); if(tr_q.empty()){ e.fermer(); g_gpu=false; echecs=0; dire_moteur("arret"); } } if(!actif) echecs=0; continue; }
    std::string voc,lg; { std::lock_guard<std::recursive_mutex> l(g_m); voc=g_reg.value("vocabulaire",""); lg=g_reg.value("langues","fr,en"); }
    if(voc.size()>600){ voc.resize(600); while(!voc.empty()&&(voc.back()&0xC0)==0x80) voc.pop_back(); if(!voc.empty()&&(voc.back()&0x80)) voc.pop_back(); }
    voc=lg+";"+der[w.uid?w.uid:w.moi]+"\n"+voc; uint32_t h[4]={++num,0,(uint32_t)voc.size(),(uint32_t)w.s.size()}; std::string r; bool ok=false;
    if(e.ecrire(h,sizeof h)&&e.ecrire(voc.data(),voc.size())&&e.ecrire(w.s.data(),w.s.size()*2)&&e.ligne(r,120000)){
      try{ json j=json::parse(r); ok=true; if(!j.value("echec",false)){ std::string t=j.value("texte",""); while(!t.empty()&&isspace((unsigned char)t[0])) t.erase(0,1); while(!t.empty()&&isspace((unsigned char)t.back())) t.pop_back();
        if(!invente(t,j.value("vide",0.0),j.value("score",0.0),w.ms)){ der[w.uid?w.uid:w.moi]=j.value("langue","fr"); ajouter_ligne(w,t,j.value("langue","fr")); } } }catch(...){} }
    if(!ok&&!g_fin){ journal("moteur perdu pendant une phrase"); e.fermer(); if(g_gpu) g_force_cpu=true; std::lock_guard<std::mutex> l(tr_m); tr_q.push_front(std::move(w)); if(++echecs>=3) tr_q.clear(); }
    tr_occupe=false;
  }
  e.fermer();
}

// ---------- découpage de la parole ----------
struct Source {
  bool moi=false; std::mutex m; std::vector<int16_t> q; int64_t recu=0; // file d'attente venant de la capture
  whisper_vad_context* vad=nullptr; std::vector<int16_t> trame, avant, seg; bool parle=false; int haut=0; int bas=0; int64_t t0=0; float niv=0; Capture cap; std::string etat="arret", nom; uint64_t uid=0; // nom et uid : personnes reçues par le bot
  static const int F=512; Source()=default; ~Source(){ if(vad) whisper_vad_free(vad); }
  void pousser(const int16_t* p,size_t n){ std::lock_guard<std::mutex> l(m); if(q.size()<16000*30) q.insert(q.end(),p,p+n); recu=maintenant(); }
  void vider(){ std::lock_guard<std::mutex> l(m); q.clear(); recu=0; trame.clear(); avant.clear(); seg.clear(); parle=false; haut=bas=0; niv=0; if(vad) whisper_vad_reset_state(vad); }
  void finir(){ if(parle){ int utile=(int)seg.size()-bas*F; int ms=(int)(utile/16); if(ms>=300){ size_t n=std::min(seg.size(),(size_t)std::max(0,utile)+3200); seg.resize(n); std::lock_guard<std::mutex> l(tr_m); std::string qui; if(uid&&!moi){ std::lock_guard<std::mutex> k(m); qui=nom; } tr_q.push_back({t0,(int)(n/16),moi,std::move(seg),qui,uid}); tr_cv.notify_all(); } } seg.clear(); parle=false; haut=bas=0; }
  void avancer(){
    std::vector<int16_t> d; int64_t t=maintenant(); { std::lock_guard<std::mutex> l(m); d.swap(q); if(d.empty()&&recu&&t-recu>150) d.assign(800,0); }
    trame.insert(trame.end(),d.begin(),d.end()); const int B=F*2; size_t o=0;
    while(trame.size()-o>=(size_t)B){
      float f[F*2]; double e=0; for(int i=0;i<B;i++){ f[i]=trame[o+i]/32768.f; e+=f[i]*f[i]; } float db=10*log10(e/B+1e-10); float nv=std::max(0.f,std::min(1.f,(db+58)/46)); niv=std::max(nv,niv*0.75f);
      float pr[2]={0,0}; if(db>-62||parle){ if(vad&&whisper_vad_detect_speech_no_reset(vad,f,B)){ float* p=whisper_vad_probs(vad); int n=whisper_vad_n_probs(vad); for(int i=0;i<2&&i<n;i++) pr[i]=p[i]; } }
      for(int k=0;k<2;k++){ const int16_t* x=&trame[o+k*F];
        if(!parle){ avant.insert(avant.end(),x,x+F); if(avant.size()>16000*4/10) avant.erase(avant.begin(),avant.begin()+(avant.size()-16000*4/10)); haut=pr[k]>0.5f?haut+1:0;
          if(haut>=2){ parle=true; bas=0; seg=avant; avant.clear(); t0=maintenant()-(int64_t)seg.size()/16; } }
        else { seg.insert(seg.end(),x,x+F); bas=pr[k]<0.35f?bas+1:0; int ms=(int)seg.size()/16; int pause=ms>14000?7:ms>8000?14:27; if(bas>=pause||ms>26000) finir(); } }
      o+=B; }
    trame.erase(trame.begin(),trame.begin()+o);
  }
};
static Source g_moi, g_amis; static std::atomic<bool> g_ecoute{false}; static std::mutex g_cap_m;
static void dire_sources(){ emettre({{"type","sources"},{"moi",g_moi.etat},{"amis",g_amis.etat}}); }
static whisper_vad_context* ouvrir_vad(){
  struct Mem{ size_t o=0; }; Mem mm; whisper_model_loader l{}; l.context=&mm;
  l.read=[](void* c,void* o,size_t n)->size_t{ auto m=(Mem*)c; n=std::min(n,g_vad_n-m->o); memcpy(o,g_vad+m->o,n); m->o+=n; return n; }; l.eof=[](void* c)->bool{ return ((Mem*)c)->o>=g_vad_n; }; l.close=[](void*){};
  auto p=whisper_vad_default_context_params(); p.n_threads=1; p.use_gpu=false; auto v=whisper_vad_init_with_params(&l,p); if(v) whisper_vad_reset_state(v); return v; // sans remise à zéro, la mémoire du détecteur contient n’importe quoi
}
#include "robot.h"
static void fil_parole(){
  g_moi.vad=ouvrir_vad(); g_amis.vad=ouvrir_vad(); if(!g_moi.vad||!g_amis.vad) journal("detection de parole indisponible"); int n=0; bool avant=false;
  while(!g_fin){ Sleep(40); std::vector<std::shared_ptr<Source>> v; { std::lock_guard<std::mutex> l(g_voix_m); for(auto&x:g_voix) v.push_back(x.second); }
    if(!g_ecoute){ if(avant){ g_moi.avancer(); g_amis.avancer(); g_moi.finir(); g_amis.finir(); for(auto&x:v){ x->avancer(); x->finir(); } avant=false; } continue; } avant=true; g_moi.avancer(); g_amis.avancer(); for(auto&x:v) x->avancer();
    if(++n%2==0){ float m=g_moi.niv,a=g_amis.niv; bool mp=g_moi.parle,ap=g_amis.parle; json p=json::array(); for(auto&x:v){ (x->moi?m:a)=std::max(x->moi?m:a,x->niv); if(x->parle){ (x->moi?mp:ap)=true; if(!x->moi){ std::lock_guard<std::mutex> l(x->m); p.push_back(x->nom); } } }
      emettre({{"type","niv"},{"m",std::round(m*100)/100},{"a",std::round(a*100)/100},{"mp",mp},{"ap",ap},{"p",p}}); } }
}
static std::atomic<bool> g_seul{false}; // « Je suis seul » : le son du PC n'est pas écouté du tout
static void ouvrir_captures(){
  std::lock_guard<std::mutex> l(g_cap_m); std::string src,mic; { std::lock_guard<std::recursive_mutex> k(g_m); src=g_reg.value("source","discord"); mic=g_reg.value("micro",""); }
  for(Source* s:{&g_moi,&g_amis}){ s->cap.arreter(); s->vider(); s->cap.sortie=[s](const int16_t* p,size_t n){ s->pousser(p,n); }; s->cap.etat=[s](const std::string& e){ s->etat=e; journal("source %s : %s",s->moi?"micro":"amis",e.c_str()); dire_sources(); }; }
  if(src=="bot"&&!g_seul){ g_moi.etat=g_amis.etat="bot"; dire_sources(); return bot_lancer(); } bot_finir(); // le bot reçoit aussi ma voix : le micro n'est pas ouvert
  g_moi.cap.lancer(Capture::MICRO,mic); if(g_seul){ g_amis.etat="seul"; return dire_sources(); } std::string essai=env(L"PARLOTE_TEST_AMIS"); // remplace Discord par une entrée audio, pour les essais
  if(!essai.empty()) g_amis.cap.lancer(Capture::MICRO,essai); else g_amis.cap.lancer(src=="tout"?Capture::TOUT:Capture::DISCORD,"");
}
static void arreter_ecoute(int patience=600000){
  if(!g_ecoute.exchange(false)) return;
  { std::lock_guard<std::mutex> l(g_cap_m); g_moi.cap.arreter(); g_amis.cap.arreter(); } { std::lock_guard<std::mutex> l(g_bot_m); g_bot_actif=false; if(g_bot_robot) g_bot_robot->ordre({{"ordre","quitter"}}); } Sleep(120); g_moi.etat=g_amis.etat="arret"; dire_sources();
  emettre({{"type","fin_en_cours"}}); int64_t lim=maintenant()+patience; while(maintenant()<lim){ { std::lock_guard<std::mutex> l(tr_m); if(tr_q.empty()&&!tr_occupe) break; } { std::lock_guard<std::recursive_mutex> l(g_m); if(g_moteur=="erreur") break; } Sleep(50); }
  { std::lock_guard<std::mutex> l(tr_m); tr_q.clear(); } bot_finir(); { std::lock_guard<std::mutex> l(g_voix_m); g_voix.clear(); }
  std::lock_guard<std::recursive_mutex> l(g_m); auto i=g_convs.find(g_active); std::string id=g_active; g_active.clear(); g_marque=0;
  if(i!=g_convs.end()){ i->second.fin=maintenant(); if(i->second.l.empty()){ std::error_code e; fs::remove(g_dir/L"conversations"/w16(id+".json"),e); g_convs.erase(i); emettre({{"type","arrete"},{"id",id},{"vide",true}}); } else { sauver(i->second); emettre({{"type","arrete"},{"id",id},{"vide",false}}); } }
}
static void marquer(){
  std::lock_guard<std::recursive_mutex> l(g_m); auto i=g_convs.find(g_active); if(i==g_convs.end()) return; g_marque=maintenant(); std::vector<int> ids;
  for(auto&x:i->second.l) if(x.t+x.ms>=g_marque-60000&&!x.garde){ x.garde=true; ids.push_back(x.id); } sauver(i->second); emettre({{"type","marque"},{"ids",ids}}); MessageBeep(MB_OK);
}

// ---------- tri des idées par Claude Code ----------
static std::wstring dans_chemin(const std::wstring& liste){ // cherche claude dans une variable PATH
  std::wstringstream s(liste); std::wstring d; std::error_code e; while(std::getline(s,d,L';')){ if(d.empty()) continue; wchar_t b[2048]; DWORD n=ExpandEnvironmentStringsW(d.c_str(),b,2048); if(!n||n>2048) continue; for(auto f:{L"claude.exe",L"claude.cmd"}){ fs::path p=fs::path(b)/f; if(fs::is_regular_file(p,e)) return p.wstring(); } } return L"";
}
static std::wstring trouver_claude(){
  std::string essai=env(L"PARLOTE_TEST_CLAUDE"); if(!essai.empty()) return essai=="absent"?L"":w16(essai);
  std::error_code e; std::string u=dossier(FOLDERID_Profile), l=dossier(FOLDERID_LocalAppData), r=dossier(FOLDERID_RoamingAppData);
  for(auto&p:{fs::path(w16(u))/L".local/bin/claude.exe",fs::path(w16(l))/L"Microsoft/WinGet/Links/claude.exe",fs::path(w16(r))/L"npm/claude.cmd"}) if(fs::is_regular_file(p,e)) return fs::path(p).make_preferred().wstring();
  for(auto&d:fs::directory_iterator(fs::path(w16(l))/L"Microsoft/WinGet/Packages",e)) if(d.path().filename().wstring().rfind(L"Anthropic.ClaudeCode",0)==0&&fs::is_regular_file(d.path()/L"claude.exe",e)) return (d.path()/L"claude.exe").wstring();
  // le PATH du registre est à jour même si Claude Code vient d'être installé
  for(auto k:{std::make_pair(HKEY_CURRENT_USER,L"Environment"),std::make_pair(HKEY_LOCAL_MACHINE,L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Environment")}){ std::vector<wchar_t> b(32768); DWORD n=(DWORD)(b.size()*2); if(!RegGetValueW(k.first,k.second,L"Path",RRF_RT_REG_SZ|RRF_RT_REG_EXPAND_SZ|RRF_NOEXPAND,nullptr,b.data(),&n)){ auto p=dans_chemin(b.data()); if(!p.empty()) return p; } }
  std::vector<wchar_t> b(32768); DWORD n=GetEnvironmentVariableW(L"PATH",b.data(),(DWORD)b.size()); return n&&n<b.size()?dans_chemin(b.data()):L"";
}
static void console_claude(bool connecter){ // ouvre une fenêtre que l'utilisateur voit et contrôle
  std::wstring c=trouver_claude(), a=connecter&&!c.empty()?L"/k \"\""+c+L"\"\"":L"/k winget install --id Anthropic.ClaudeCode -e";
  ShellExecuteW(nullptr,L"open",L"cmd.exe",a.c_str(),w16(dossier(FOLDERID_Profile)).c_str(),SW_SHOWNORMAL);
}
static json lire_presse(){ // le texte copié, seulement quand on clique sur « Coller la réponse », et seulement s'il ressemble à un tri
  std::string t; for(int i=0;i<20;i++){ if(!OpenClipboard(nullptr)){ Sleep(25); continue; } if(HANDLE h=GetClipboardData(CF_UNICODETEXT)) if(auto p=(const wchar_t*)GlobalLock(h)){ size_t n=GlobalSize(h)/sizeof(wchar_t); t=u8(std::wstring(p,wcsnlen(p,n)).c_str()); GlobalUnlock(h); } CloseClipboard(); break; }
  bool bon=t.find("\"projets\"")!=std::string::npos||t.find("<conversation>")!=std::string::npos; return {{"texte",bon?t:std::string()}};
}
static json demander_claude(const std::string& demande){
  static std::mutex un; std::unique_lock<std::mutex> seul(un,std::try_to_lock); if(!seul) return {{"etat","occupe"}};
  std::wstring exe=trouver_claude(); if(exe.empty()) return {{"etat","absent"}}; if(demande.empty()) return {{"etat","erreur"},{"texte","demande vide"}};
  std::error_code ec; fs::path ici=g_dir/L"tri"; fs::create_directories(ici,ec);
  // aucun outil, aucun connecteur, rien d'enregistré : Claude lit le texte et répond, c'est tout
  std::wstring opt=L" -p --output-format json --model sonnet --tools \"\" --strict-mcp-config --disable-slash-commands --no-session-persistence --system-prompt \"You sort ideas from a voice call transcript. You answer with JSON only.\"";
  bool cmd=exe.size()>4&&!_wcsicmp(exe.c_str()+exe.size()-4,L".cmd"); std::wstring cl=cmd?L"cmd.exe /d /s /c \"\""+exe+L"\""+opt+L"\"":L"\""+exe+L"\""+opt;
  SECURITY_ATTRIBUTES sa{sizeof sa,nullptr,TRUE}; HANDLE ir,iw,orr,ow; CreatePipe(&ir,&iw,&sa,1<<16); CreatePipe(&orr,&ow,&sa,1<<16); SetHandleInformation(iw,HANDLE_FLAG_INHERIT,0); SetHandleInformation(orr,HANDLE_FLAG_INHERIT,0);
  HANDLE lg=CreateFileW((g_dir/L"tri.txt").c_str(),GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,CREATE_ALWAYS,0,nullptr);
  STARTUPINFOW si{}; si.cb=sizeof si; si.dwFlags=STARTF_USESTDHANDLES; si.hStdInput=ir; si.hStdOutput=ow; si.hStdError=lg; PROCESS_INFORMATION pi{};
  BOOL ok=CreateProcessW(nullptr,&cl[0],nullptr,nullptr,TRUE,CREATE_NO_WINDOW|CREATE_SUSPENDED,nullptr,ici.c_str(),&si,&pi); CloseHandle(ir); CloseHandle(ow); if(lg!=INVALID_HANDLE_VALUE) CloseHandle(lg);
  if(!ok){ CloseHandle(iw); CloseHandle(orr); return {{"etat","erreur"},{"texte",tr("Windows n’a pas pu lancer Claude Code.")}}; }
  HANDLE jb=CreateJobObjectW(nullptr,nullptr); JOBOBJECT_EXTENDED_LIMIT_INFORMATION ji{}; ji.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE; SetInformationJobObject(jb,JobObjectExtendedLimitInformation,&ji,sizeof ji); AssignProcessToJobObject(jb,pi.hProcess); ResumeThread(pi.hThread); CloseHandle(pi.hThread);
  std::thread ecr([&]{ const char* c=demande.data(); size_t n=demande.size(); while(n){ DWORD k; if(!WriteFile(iw,c,(DWORD)std::min<size_t>(n,1<<15),&k,nullptr)||!k) break; c+=k; n-=k; } CloseHandle(iw); });
  std::string out; int64_t lim=maintenant()+240000; bool long_=false;
  while(true){ DWORD d=0; if(!PeekNamedPipe(orr,nullptr,0,nullptr,&d,nullptr)) break; if(d){ char b[8192]; DWORD k; if(!ReadFile(orr,b,std::min<DWORD>(d,8192),&k,nullptr)) break; out.append(b,k); continue; } if(WaitForSingleObject(pi.hProcess,40)==WAIT_OBJECT_0){ DWORD z=0; if(!PeekNamedPipe(orr,nullptr,0,nullptr,&z,nullptr)||!z) break; } if(g_fin||maintenant()>lim){ long_=true; break; } }
  CloseHandle(jb); ecr.join(); WaitForSingleObject(pi.hProcess,2000); CloseHandle(pi.hProcess); CloseHandle(orr);
  if(long_){ journal("tri : trop long"); return {{"etat","erreur"},{"texte",tr("Claude n’a pas répondu au bout de quatre minutes.")}}; }
  std::string t; bool faute=true; try{ json j=json::parse(out); if(j.is_array()){ json f; for(auto&x:j) if(x.value("type","")=="result") f=x; j=f; } t=j.value("result",""); faute=j.value("is_error",false); }catch(...){ t=out.substr(0,300); if(t.empty()) t=lire_f(g_dir/L"tri.txt").substr(0,300); }
  if(!faute&&!t.empty()) return {{"etat","ok"},{"texte",t}};
  journal("tri : %s",t.c_str()); std::string s=simple(t); bool cx=false; for(auto m:{"login","log in","logged in","signed in","sign in","authentication","oauth","api key"}) if(s.find(m)!=std::string::npos) cx=true;
  return {{"etat",cx?"connexion":"erreur"},{"texte",t}};
}

// ---------- mise à jour ----------
#include "maj.h"

// ---------- fenêtre ----------
static std::wstring chemin_appli(const wchar_t* exe){ for(HKEY r:{HKEY_LOCAL_MACHINE,HKEY_CURRENT_USER}){ wchar_t b[MAX_PATH]; DWORD n=sizeof b; if(!RegGetValueW(r,(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\"+std::wstring(exe)).c_str(),nullptr,RRF_RT_REG_SZ,nullptr,b,&n)&&GetFileAttributesW(b)!=INVALID_FILE_ATTRIBUTES) return b; } return L""; }
static void ouvrir_fenetre(const std::string& url){
  std::wstring u=w16(url), nav=chemin_appli(L"msedge.exe"); if(nav.empty()) nav=chemin_appli(L"chrome.exe");
  if(!nav.empty()){ std::wstring cl=L"\""+nav+L"\" --app="+u+L" --user-data-dir=\""+(g_dir/L"fenetre").wstring()+L"\" --window-size=1240,820 --no-first-run --no-default-browser-check --disable-background-mode --disable-sync";
    STARTUPINFOW si{}; si.cb=sizeof si; PROCESS_INFORMATION pi{}; if(CreateProcessW(nullptr,&cl[0],nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi)){ CloseHandle(pi.hThread); CloseHandle(pi.hProcess); return; } }
  ShellExecuteW(nullptr,L"open",u.c_str(),nullptr,nullptr,SW_SHOWNORMAL);
}

static int appli(){
  std::string suite=env(L"PARLOTE_SUITE"); SetEnvironmentVariableW(L"PARLOTE_SUITE",nullptr); // « ok » : on prend la suite de l'ancienne version ; « rate » : la nouvelle n'a pas démarré
  HANDLE mx=CreateMutexW(nullptr,TRUE,L"Local\\Parlote-une-seule-fenetre");
  for(int i=0;i<60&&!suite.empty()&&GetLastError()==ERROR_ALREADY_EXISTS;i++){ if(mx) CloseHandle(mx); Sleep(250); mx=CreateMutexW(nullptr,TRUE,L"Local\\Parlote-une-seule-fenetre"); }
  if(GetLastError()==ERROR_ALREADY_EXISTS){ std::string u=lire_f(g_dir/L"adresse.txt"); if(!u.empty()) ouvrir_fenetre(u); return 0; }
  SetEnvironmentVariableW(L"GGML_DISABLE_VULKAN",L"1"); _putenv("GGML_DISABLE_VULKAN=1"); whisper_log_set([](ggml_log_level,const char*,void*){},nullptr);
  g_job=CreateJobObjectW(nullptr,nullptr); if(g_job){ JOBOBJECT_EXTENDED_LIMIT_INFORMATION i{}; i.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE; SetInformationJobObject(g_job,JobObjectExtendedLimitInformation,&i,sizeof i); }
  g_moi.moi=true; lire_langues(); charger(); bot_charger();
  unsigned char rnd[16]; BCryptGenRandom(nullptr,rnd,16,BCRYPT_USE_SYSTEM_PREFERRED_RNG); char cle[33]; for(int i=0;i<16;i++) snprintf(cle+2*i,3,"%02x",rnd[i]); std::string CLE=env(L"PARLOTE_CLE"); if(CLE.empty()) CLE=cle;

  httplib::Server S; S.new_task_queue=[]{ return new httplib::ThreadPool(24); }; int port=0; std::string hote;
  // seul ce PC, avec la clé donnée à la fenêtre, peut parler à l'appli
  S.set_pre_routing_handler([&](const httplib::Request& q,httplib::Response& r){
    if(q.get_header_value("Host")!=hote){ r.status=403; return httplib::Server::HandlerResponse::Handled; }
    if(q.path.rfind("/api/",0)==0&&q.get_header_value("X-Cle")!=CLE&&q.get_param_value("cle")!=CLE){ r.status=403; return httplib::Server::HandlerResponse::Handled; }
    return httplib::Server::HandlerResponse::Unhandled; });
  S.set_payload_max_length(8<<20); S.set_keep_alive_timeout(300); S.set_read_timeout(300); S.set_write_timeout(300);
  auto rep=[](httplib::Response& r,const json& j){ r.set_header("Cache-Control","no-store"); r.set_content(js(j),"application/json; charset=utf-8"); };
  auto corps=[](const httplib::Request& q){ try{ json j=json::parse(q.body.empty()?"{}":q.body); return j.is_object()?j:json::object(); }catch(...){ return json::object(); } };
  S.Get("/",[](const httplib::Request&,httplib::Response& r){ r.set_header("Content-Security-Policy","default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; font-src data:; img-src data:; connect-src 'self'; frame-ancestors 'none'"); r.set_header("Referrer-Policy","no-referrer"); r.set_header("Cache-Control","no-store"); r.set_content(page_langue(),"text/html; charset=utf-8"); });
  S.Get("/api/etat",[&](const httplib::Request&,httplib::Response& r){
    json m=json::array(); for(auto&x:lister_micros()) m.push_back({{"id",x.id},{"nom",x.nom}});
    std::lock_guard<std::recursive_mutex> l(g_m); json c=json::array(); for(auto i=g_convs.rbegin();i!=g_convs.rend();++i) c.push_back(jc(i->second,false));
    rep(r,{{"active",g_active},{"version",VERSION},{"maj",jmaj()},{"reglages",g_reg},{"modele",jmod()},{"moteur",{{"etat",g_moteur},{"gpu",g_gpu},{"cpu_force",g_force_cpu}}},{"sources",{{"moi",g_moi.etat},{"amis",g_amis.etat}}},{"micros",m},{"conversations",c},{"bot",jbot()},{"langues_voix",langues_voix()},{"discord",trouver_discord()!=0},{"dossier",u8(g_docs.c_str())}}); });
  S.Get("/api/flux",[&](const httplib::Request&,httplib::Response& r){ g_clients++; g_vu=true; uint64_t d; { std::lock_guard<std::mutex> l(ev_m); d=ev_n; } auto p=std::make_shared<uint64_t>(d); r.set_header("Cache-Control","no-store");
    r.set_chunked_content_provider("text/event-stream",[p](size_t,httplib::DataSink& s){ std::string b; { std::unique_lock<std::mutex> l(ev_m); ev_cv.wait_for(l,std::chrono::seconds(2),[&]{ return g_fin||ev_n>*p; }); for(auto&e:ev_q) if(e.first>*p) b+="data: "+e.second+"\n\n"; *p=ev_n; } if(g_fin) return false; if(b.empty()) b=": \n\n"; return s.write(b.data(),b.size()); },[](bool){ g_clients--; }); });
  S.Post("/api/demarrer",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q);
    { std::lock_guard<std::recursive_mutex> l(g_m); if(!g_active.empty()||g_ecoute) return rep(r,{{"id",g_active}}); if(!modele_la()){ r.status=409; return rep(r,{{"erreur","modele"}}); } if(g_reg["source"]=="bot"&&!b.value("seul",false)&&!jbot()["la"].get<bool>()){ r.status=409; return rep(r,{{"erreur","bot"}}); }
      Conv c; c.debut=maintenant(); c.id=date_txt(c.debut,"%04d%02d%02d-%02d%02d")+"-"+std::to_string(c.debut%100000); c.titre=b.value("titre",""); g_convs[c.id]=c; g_active=c.id; g_marque=0; if(g_moteur=="erreur") g_moteur="arret"; }
    g_seul=b.value("seul",false); ouvrir_captures(); g_ecoute=true; std::lock_guard<std::recursive_mutex> l(g_m); emettre({{"type","demarre"},{"conv",jc(g_convs[g_active],true)}}); rep(r,{{"id",g_active}}); });
  S.Post("/api/arreter",[&](const httplib::Request&,httplib::Response& r){ arreter_ecoute(); rep(r,json::object()); });
  S.Post("/api/marquer",[&](const httplib::Request&,httplib::Response& r){ marquer(); rep(r,json::object()); });
  S.Get("/api/conversation",[&](const httplib::Request& q,httplib::Response& r){ std::lock_guard<std::recursive_mutex> l(g_m); auto i=g_convs.find(q.get_param_value("id")); if(i==g_convs.end()){ r.status=404; return; } rep(r,jc(i->second,true)); });
  S.Get("/api/projets",[&](const httplib::Request&,httplib::Response& r){ std::lock_guard<std::recursive_mutex> l(g_m); json a=json::array(); // les idées triées de toutes les conversations, pour le menu des projets
    for(auto i=g_convs.rbegin();i!=g_convs.rend();++i){ const Conv& c=i->second; if(!c.tri.is_object()||!c.tri.contains("projets")||!c.tri["projets"].is_array()||c.tri["projets"].empty()) continue; bool seul=std::all_of(c.l.begin(),c.l.end(),[](const Ligne& x){ return x.qui=="moi"; }); a.push_back({{"id",c.id},{"titre",c.titre},{"debut",c.debut},{"seul",seul},{"tri",c.tri}}); } rep(r,a); });
  S.Post("/api/conversation",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q); std::lock_guard<std::recursive_mutex> l(g_m); auto i=g_convs.find(b.value("id","")); if(i==g_convs.end()){ r.status=404; return; }
    if(b.value("supprimer",false)){ if(i->first==g_active){ r.status=409; return; } std::error_code e; fs::remove(g_dir/L"conversations"/w16(i->first+".json"),e); fs::remove(g_docs/w16("Conversation "+date_txt(i->second.debut,"%04d-%02d-%02d %02dh%02d")+".md"),e); g_convs.erase(i); return rep(r,json::object()); }
    if(b.contains("titre")&&b["titre"].is_string()) i->second.titre=b["titre"].get<std::string>().substr(0,200);
    if(b.contains("tri")&&(b["tri"].is_object()||b["tri"].is_null())) i->second.tri=b["tri"];
    if(b.contains("garde_tout")) for(auto&x:i->second.l) x.garde=false;
    sauver(i->second); rep(r,jc(i->second,false)); });
  S.Post("/api/ligne",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q); std::lock_guard<std::recursive_mutex> l(g_m); auto i=g_convs.find(b.value("conv","")); if(i==g_convs.end()){ r.status=404; return; } auto& L=i->second.l; int id=b.value("id",0); auto x=std::find_if(L.begin(),L.end(),[&](const Ligne& y){return y.id==id;}); if(x==L.end()){ r.status=404; return; }
    if(b.value("supprimer",false)) L.erase(x); else { if(b.contains("garde")&&b["garde"].is_boolean()) x->garde=b["garde"]; if(b.contains("texte")&&b["texte"].is_string()) x->texte=b["texte"]; } sauver(i->second); rep(r,json::object()); });
  S.Post("/api/reglages",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q); bool son=false; { std::lock_guard<std::recursive_mutex> l(g_m); for(auto&k:b.items()) if(g_reg.contains(k.key())&&g_reg[k.key()].type()==k.value().type()){ if((k.key()=="micro"||k.key()=="source")&&g_reg[k.key()]!=k.value()) son=true; g_reg[k.key()]=k.value(); } ecrire(g_dir/L"reglages.json",g_reg.dump(1,' ',false,json::error_handler_t::replace)); } if(son&&g_ecoute) ouvrir_captures(); std::lock_guard<std::recursive_mutex> l(g_m); rep(r,g_reg); });
  S.Post("/api/modele",[&](const httplib::Request& q,httplib::Response& r){ if(corps(q).value("arreter",false)){ g_dl_stop=true; return rep(r,jmod()); } if(!modele_la()&&!g_dl.exchange(true)){ g_dl_stop=false; { std::lock_guard<std::recursive_mutex> l(g_m); g_dl_err=""; } lancer(telecharger); } rep(r,jmod()); });
  S.Get("/api/claude",[&](const httplib::Request&,httplib::Response& r){ rep(r,{{"present",!trouver_claude().empty()}}); });
  S.Post("/api/claude",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q); if(b.value("site",false)) ShellExecuteW(nullptr,L"open",L"https://claude.ai/new",nullptr,nullptr,SW_SHOWNORMAL); else console_claude(b.value("connecter",false)); rep(r,json::object()); });
  S.Get("/connexion",[&](const httplib::Request& q,httplib::Response& r){ // le navigateur revient de Discord, avec un code qui ne sert qu'une fois
    bool ok=bot_retour(q.get_param_value("code")); if(ok) dire_bot(); r.set_header("Content-Security-Policy","default-src 'none'; style-src 'unsafe-inline'; frame-ancestors 'none'"); r.set_header("Referrer-Policy","no-referrer"); r.set_header("Cache-Control","no-store");
    r.set_content("<!doctype html><html lang=\""+langue_ui()+"\" dir=\""+(langue_ui()=="ar"||langue_ui()=="he"?"rtl":"ltr")+std::string("\"><meta charset=\"utf-8\"><title>Parlote</title><style>body{margin:0;min-height:100vh;display:grid;place-content:center;padding:24px;background:#18233a;color:#e8eef7;font:17px/1.5 'Segoe UI',system-ui,sans-serif}h1{font-size:30px;line-height:1.15;letter-spacing:-.02em;margin:0 0 10px}p{margin:0;max-width:44ch;color:#a3b2cb}</style><h1>")+(ok?tr("C’est bon, tu es connecté"):tr("La connexion n’a pas marché"))+"</h1><p>"+(ok?tr("Tu peux fermer cet onglet et retourner dans Parlote."):tr("Retourne dans Parlote et clique à nouveau sur « Se connecter avec Discord »."))+"</p></html>","text/html; charset=utf-8"); });
  S.Post("/api/bot",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q); std::string faute, o=b.value("ouvrir","");
    if(o=="portail") ShellExecuteW(nullptr,L"open",L"https://discord.com/developers/applications?new_application=true",nullptr,nullptr,SW_SHOWNORMAL);
    if(o=="inviter"){ std::string a; { std::lock_guard<std::recursive_mutex> l(g_m); a=g_bot[g_bot["mode"]=="perso"?"app":"app_commun"]; } if(!a.empty()&&a.find_first_not_of("0123456789")==std::string::npos) ShellExecuteW(nullptr,L"open",w16("https://discord.com/oauth2/authorize?client_id="+a+"&scope=bot&permissions=1051648").c_str(),nullptr,nullptr,SW_SHOWNORMAL); } // voir le salon, y écrire, s'y connecter
    if(b.contains("cle")&&b["cle"].is_string()){ std::string c=b["cle"]; c.erase(std::remove_if(c.begin(),c.end(),[](unsigned char x){return x<=32||x=='"';}),c.end()); if(c.size()<30||c.size()>200||std::count(c.begin(),c.end(),'.')!=2||c.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-")!=std::string::npos) faute="forme"; else faute=bot_verifier(c); if(faute.empty()){ std::lock_guard<std::recursive_mutex> l(g_m); g_bot["mode"]="perso"; bot_sauver(); } }
    if(b.value("connexion",false)&&!g_bot_actif) faute=bot_connecter(port);
    if(b.contains("mode")&&!g_bot_actif&&(b["mode"]=="perso"||b["mode"]=="commun")){ std::lock_guard<std::recursive_mutex> l(g_m); g_bot["mode"]=b["mode"]; bot_sauver(); }
    if(b.value("actualiser",false)&&!g_bot_actif&&g_bot["mode"]=="perso"){ std::string c; { std::lock_guard<std::recursive_mutex> l(g_m); c=montrer_cle(g_bot["cle"]); } if(!c.empty()) faute=bot_verifier(c); }
    if(b.value("oublier",false)&&!g_bot_actif) bot_oublier();
    json x=jbot(); if(!faute.empty()) x["faute"]=faute; rep(r,x); });
  S.Post("/api/presse",[&](const httplib::Request&,httplib::Response& r){ rep(r,lire_presse()); });
  S.Post("/api/trier",[&](const httplib::Request& q,httplib::Response& r){ rep(r,demander_claude(corps(q).value("demande",""))); });
  S.Post("/api/soutien",[&](const httplib::Request&,httplib::Response& r){ ShellExecuteW(nullptr,L"open",L"https://github.com/RahWo2/parlote#support-parlote",nullptr,nullptr,SW_SHOWNORMAL); rep(r,json::object()); });
  S.Post("/api/maj",[&](const httplib::Request& q,httplib::Response& r){ json b=corps(q); std::string o=b.value("ouvrir","");
    if(o=="page") ShellExecuteW(nullptr,L"open",L"https://rahwo2.github.io/parlote/",nullptr,nullptr,SW_SHOWNORMAL); else if(o=="nouveautes") ShellExecuteW(nullptr,L"open",L"https://github.com/RahWo2/parlote/blob/main/CHANGELOG.md",nullptr,nullptr,SW_SHOWNORMAL);
    else { std::lock_guard<std::recursive_mutex> l(g_m); if(!g_active.empty()||g_ecoute){ r.status=409; return; } if((g_maj=="dispo"||g_maj=="erreur")&&!g_maj_va.exchange(true)){ bool encore=g_maj=="erreur"; g_maj_recu=0; dire_maj("charge"); lancer([encore]{ installer_maj(encore); }); } }
    rep(r,jmaj()); });
  S.Post("/api/dossier",[&](const httplib::Request&,httplib::Response& r){ ShellExecuteW(nullptr,L"open",g_docs.c_str(),nullptr,nullptr,SW_SHOWNORMAL); rep(r,json::object()); });

  std::string pf=env(L"PARLOTE_PORT"); if(!pf.empty()){ port=atoi(pf.c_str()); bool pris=S.bind_to_port("127.0.0.1",port); for(int i=0;i<40&&!pris&&!suite.empty();i++){ Sleep(250); pris=S.bind_to_port("127.0.0.1",port); } if(!pris) port=suite.empty()?-1:S.bind_to_any_port("127.0.0.1"); SetEnvironmentVariableW(L"PARLOTE_PORT",nullptr); SetEnvironmentVariableW(L"PARLOTE_CLE",nullptr); } else port=S.bind_to_any_port("127.0.0.1");
  if(port<=0){ MessageBoxW(nullptr,w16(tr("Parlote n’a pas pu démarrer : Windows refuse d’ouvrir un port local.")).c_str(),L"Parlote",MB_ICONERROR); return 1; }
  hote="127.0.0.1:"+std::to_string(port); std::string url="http://"+hote+"/?cle="+CLE; ecrire(g_dir/L"adresse.txt",url); journal("demarrage %s, port %d%s%s",VERSION,port,suite.empty()?"":", suite : ",suite.c_str()); if(suite=="rate"){ std::lock_guard<std::recursive_mutex> l(g_m); g_maj="erreur"; }
  std::thread http([&]{ S.listen_after_bind(); }), mo(fil_moteur), pa(fil_parole);
  std::thread touche([]{ if(!RegisterHotKey(nullptr,1,MOD_CONTROL|MOD_ALT|0x4000,'G')) journal("raccourci Ctrl+Alt+G deja pris"); MSG m; while(!g_fin){ while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)) if(m.message==WM_HOTKEY) marquer(); Sleep(60); } UnregisterHotKey(nullptr,1); });
  bool fen=env(L"PARLOTE_SANS_FENETRE").empty(); if(suite.empty()&&fen) ouvrir_fenetre(url);
  if(suite=="ok") if(HANDLE h=OpenEventW(EVENT_MODIFY_STATE,FALSE,L"Local\\Parlote-nouvelle-version-prete")){ SetEvent(h); CloseHandle(h); }
  lancer([]{ menage_maj(); }); lancer([]{ Sleep(2000); for(int essais=0;!g_fin;){ bool ok=chercher_maj(); int s=ok||++essais>5?21600:essais*20; if(s==21600) essais=0; for(int i=0;i<s&&!g_fin;i++) Sleep(1000); } });
  if(!suite.empty()) for(int i=0;i<80&&!g_clients;i++) Sleep(250); // la fenêtre déjà ouverte se rebranche toute seule ; si elle a été fermée entre-temps, on en ouvre une
  if(!suite.empty()&&!g_clients&&fen) ouvrir_fenetre(url);
  int64_t seul=maintenant(); while(!g_redemarrer){ Sleep(250); if(g_clients>0) seul=maintenant(); else if(maintenant()-seul>(g_vu?6000:180000)) break; }
  // la fenêtre est fermée : on n'écoute plus rien
  arreter_ecoute(45000); g_dl_stop=true; g_fin=true; ev_cv.notify_all(); S.stop(); http.join(); mo.join(); pa.join(); touche.join(); std::error_code e; fs::remove(g_dir/L"adresse.txt",e); journal("arret"); if(g_redemarrer){ if(mx) CloseHandle(mx); if(g_job){ CloseHandle(g_job); g_job=nullptr; } passer_la_main(port,CLE); } return 0;
}

int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int){
  int n; LPWSTR* a=CommandLineToArgvW(GetCommandLineW(),&n);
  std::string d=env(L"PARLOTE_DOSSIER"); g_dir=d.empty()?fs::path(w16(dossier(FOLDERID_LocalAppData)))/L"Parlote":fs::path(w16(d)); g_docs=d.empty()?fs::path(w16(dossier(FOLDERID_Documents)))/L"Parlote":g_dir/L"documents";
  if(n>=3&&!wcscmp(a[1],L"--moteur")) { int r=moteur_main(u8(a[2]),!(n>=4&&!wcscmp(a[3],L"--cpu"))); fflush(stdout); TerminateProcess(GetCurrentProcess(),r); }
  if(n>=2&&!wcscmp(a[1],L"--bot")){ int r=parlote_bot(); fflush(stdout); TerminateProcess(GetCurrentProcess(),r); }
  std::error_code e; fs::create_directories(g_dir/L"conversations",e); fs::create_directories(g_docs,e);
  if(fs::exists(g_dir/L"journal.txt",e)&&fs::file_size(g_dir/L"journal.txt",e)>500000) fs::remove(g_dir/L"journal.txt",e);
  int r=appli(); TerminateProcess(GetCurrentProcess(),r); return r;
}

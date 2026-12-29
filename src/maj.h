// Mise à jour en un clic. Le site du projet donne le numéro de la dernière version, l'adresse du fichier et son empreinte.
// L'ancien fichier est gardé à côté jusqu'à ce que le nouveau ait bien démarré : s'il ne démarre pas, l'ancien revient.
#include "version.h"
static const char* MAJ_ANNONCE="https://rahwo2.github.io/parlote/version.json"; static const char* MAJ_FICHIERS="https://github.com/RahWo2/parlote/raw/";
static std::string g_maj="", g_maj_version, g_maj_url, g_maj_sha; static int64_t g_maj_taille=0; static std::atomic<int64_t> g_maj_recu{0}; static std::atomic<bool> g_maj_va{false}, g_redemarrer{false};
static fs::path mon_exe(){ wchar_t b[2048]; DWORD n=GetModuleFileNameW(nullptr,b,2048); return n&&n<2048?fs::path(b):fs::path(); }
static fs::path a_cote(const wchar_t* s){ fs::path p=mon_exe(); p+=s; return p; }
static json jmaj(){ std::lock_guard<std::recursive_mutex> l(g_m); return {{"etat",g_maj},{"version",g_maj_version},{"recu",g_maj_recu.load()},{"total",g_maj_taille}}; }
static void dire_maj(const std::string& e){ { std::lock_guard<std::recursive_mutex> l(g_m); g_maj=e; } emettre({{"type","maj"},{"maj",jmaj()}}); }

// « 1.10.2 » → 1, 10, 2 ; tout autre texte est refusé
static bool lire_version(const std::string& s,std::array<int,3>& v){ int n=0; return s.size()<16&&sscanf(s.c_str(),"%5d.%5d.%5d%n",&v[0],&v[1],&v[2],&n)==3&&n==(int)s.size()&&s.find_first_not_of("0123456789.")==std::string::npos; }

// Lit une adresse https et donne les morceaux à « prendre », qui répond false pour arrêter. http n'est accepté que pour les essais, sur ce PC.
static bool lire_web(const std::string& url,const std::function<bool(const char*,DWORD)>& prendre){
  std::wstring u=w16(url); URL_COMPONENTS c{}; c.dwStructSize=sizeof c; wchar_t h[256],p[2048]; c.lpszHostName=h; c.dwHostNameLength=256; c.lpszUrlPath=p; c.dwUrlPathLength=2048; if(!WinHttpCrackUrl(u.c_str(),0,0,&c)){ journal("mise a jour : adresse illisible (%lu)",GetLastError()); return false; }
  bool sur=c.nScheme==INTERNET_SCHEME_HTTPS; if(!sur&&wcscmp(h,L"127.0.0.1")){ journal("mise a jour : adresse refusee"); return false; } bool ok=false;
  HINTERNET s=WinHttpOpen(L"Parlote/" VERSION_L,sur?WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY:WINHTTP_ACCESS_TYPE_NO_PROXY,nullptr,nullptr,0), k=s?WinHttpConnect(s,h,c.nPort,0):nullptr, r=k?WinHttpOpenRequest(k,L"GET",p,nullptr,nullptr,nullptr,WINHTTP_FLAG_REFRESH|(sur?WINHTTP_FLAG_SECURE:0)):nullptr;
  if(s) WinHttpSetTimeouts(s,15000,15000,30000,30000);
  if(r&&WinHttpSendRequest(r,nullptr,0,nullptr,0,0,0)&&WinHttpReceiveResponse(r,nullptr)){ DWORD code=0,n=sizeof code; WinHttpQueryHeaders(r,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,nullptr,&code,&n,nullptr);
    if(code==200){ std::vector<char> b(1<<17); while(!g_fin){ DWORD x=0; if(!WinHttpReadData(r,b.data(),(DWORD)b.size(),&x)){ journal("mise a jour : connexion coupee (%lu)",GetLastError()); break; } if(!x){ ok=true; break; } if(!prendre(b.data(),x)) break; } } else journal("mise a jour : reponse %d",(int)code); }
  else journal("mise a jour : site injoignable (%lu)",GetLastError());
  if(r) WinHttpCloseHandle(r); if(k) WinHttpCloseHandle(k); if(s) WinHttpCloseHandle(s); return ok;
}

static bool chercher_maj(bool encore=false){ // false : le site n'a pas répondu, à réessayer bientôt
  std::string essai=env(L"PARLOTE_TEST_MAJ"), t; if(essai.empty()&&!env(L"PARLOTE_SANS_FENETRE").empty()) return true;
  if(!lire_web(essai.empty()?MAJ_ANNONCE:essai,[&](const char* d,DWORD n){ t.append(d,n); return t.size()<65536; })) return false;
  try{ json j=json::parse(t); std::string v=j.at("version"), url=j.at("url"), sha=j.at("sha256"); int64_t taille=j.at("taille"); std::string suite; /* après un retour en arrière, l'échec reste affiché */ std::array<int,3> a,b; if(!lire_version(v,a)||!lire_version(VERSION,b)||a<=b){ journal("mise a jour : %s est la derniere version",VERSION); return true; }
    if((essai.empty()&&url.rfind(MAJ_FICHIERS,0)!=0)||sha.size()!=64||sha.find_first_not_of("0123456789abcdef")!=std::string::npos||taille<1000000||taille>500000000){ journal("mise a jour : annonce refusee"); return true; }
    { std::lock_guard<std::recursive_mutex> l(g_m); if(!encore&&(g_maj=="charge"||g_maj=="redemarre"||(g_maj!=""&&v==g_maj_version))) return true; if(!encore) suite=g_maj=="erreur"&&g_maj_version.empty()?"erreur":"dispo"; g_maj_version=v; g_maj_url=url; g_maj_sha=sha; g_maj_taille=taille; } g_maj_recu=0; journal("mise a jour : %s est disponible",v.c_str()); if(!suite.empty()) dire_maj(suite);
  }catch(...){ journal("mise a jour : annonce illisible"); }
  return true;
}

static void installer_maj(bool encore){
  auto rate=[](const char* q){ journal("mise a jour ratee : %s (%lu)",q,GetLastError()); std::error_code e; fs::remove(a_cote(L".nouveau"),e); dire_maj("erreur"); g_maj_va=false; };
  if(encore) chercher_maj(true); // l'annonce a pu être corrigée depuis
  std::string url,sha; int64_t taille; { std::lock_guard<std::recursive_mutex> l(g_m); url=g_maj_url; sha=g_maj_sha; taille=g_maj_taille; }
  fs::path exe=mon_exe(), neuf=a_cote(L".nouveau"), vieux=a_cote(L".ancien"); if(exe.empty()) return rate("chemin");
  FILE* o=_wfopen(neuf.c_str(),L"wb"); if(!o) return rate("dossier protege");
  BCRYPT_ALG_HANDLE a=nullptr; BCRYPT_HASH_HANDLE h=nullptr; bool ok=!BCryptOpenAlgorithmProvider(&a,BCRYPT_SHA256_ALGORITHM,nullptr,0)&&!BCryptCreateHash(a,&h,nullptr,0,nullptr,0,0); int64_t vu=0; bool mz=true;
  ok=ok&&lire_web(url,[&](const char* d,DWORD n){ if(!g_maj_recu&&(n<2||d[0]!='M'||d[1]!='Z')) return mz=false; if(g_maj_recu+n>taille||fwrite(d,1,n,o)!=n) return false; BCryptHashData(h,(PUCHAR)d,n,0); g_maj_recu+=n; if(g_maj_recu-vu>700000){ vu=g_maj_recu; emettre({{"type","maj"},{"maj",jmaj()}}); } return true; });
  if(fflush(o)) ok=false; fclose(o); unsigned char d[32]{}; if(h){ BCryptFinishHash(h,d,32,0); BCryptDestroyHash(h); } if(a) BCryptCloseAlgorithmProvider(a,0); char s[65]; for(int i=0;i<32;i++) snprintf(s+2*i,3,"%02x",d[i]);
  if(!ok) return rate(mz?"telechargement":"pas un programme"); if(g_maj_recu!=taille||sha!=s) return rate("empreinte differente");
  if(g_ecoute) return rate("appel en cours");
  DeleteFileW(vieux.c_str()); if(!MoveFileExW(exe.c_str(),vieux.c_str(),MOVEFILE_REPLACE_EXISTING)) return rate("remplacement");
  if(!MoveFileExW(neuf.c_str(),exe.c_str(),0)){ MoveFileExW(vieux.c_str(),exe.c_str(),0); return rate("remplacement"); }
  { std::lock_guard<std::recursive_mutex> l(g_m); journal("mise a jour : %s installee, redemarrage",g_maj_version.c_str()); } dire_maj("redemarre"); Sleep(700); g_redemarrer=true;
}

static bool relancer(const fs::path& exe,int port,const std::string& cle,const char* suite,PROCESS_INFORMATION& pi){
  SetEnvironmentVariableW(L"PARLOTE_PORT",w16(std::to_string(port)).c_str()); SetEnvironmentVariableW(L"PARLOTE_CLE",w16(cle).c_str()); SetEnvironmentVariableW(L"PARLOTE_SUITE",w16(suite).c_str());
  std::wstring c=L"\""+exe.wstring()+L"\""; STARTUPINFOW si{}; si.cb=sizeof si; return CreateProcessW(exe.c_str(),&c[0],nullptr,nullptr,FALSE,0,nullptr,exe.parent_path().c_str(),&si,&pi);
}
// Dernier geste de l'ancienne version, une fois tout arrêté : lancer la nouvelle, et revenir en arrière si elle ne démarre pas.
static void passer_la_main(int port,const std::string& cle){
  fs::path exe=mon_exe(), vieux=exe; { std::wstring n=exe.wstring(); if(n.size()>7&&!n.compare(n.size()-7,7,L".ancien")) exe=n.substr(0,n.size()-7); else vieux+=L".ancien"; } // selon Windows, le fichier renommé garde ou non son nom ici
  HANDLE ok=CreateEventW(nullptr,TRUE,FALSE,L"Local\\Parlote-nouvelle-version-prete"); PROCESS_INFORMATION pi{}; bool la=relancer(exe,port,cle,"ok",pi);
  if(la){ HANDLE h[2]={ok,pi.hProcess}; if(WaitForMultipleObjects(2,h,FALSE,90000)==WAIT_OBJECT_0) return; TerminateProcess(pi.hProcess,1); WaitForSingleObject(pi.hProcess,5000); }
  journal("mise a jour : la nouvelle version n'a pas demarre, retour a l'ancienne"); fs::path mort=exe; mort+=L".nouveau"; MoveFileExW(exe.c_str(),mort.c_str(),MOVEFILE_REPLACE_EXISTING); if(MoveFileExW(vieux.c_str(),exe.c_str(),0)) relancer(exe,port,cle,"rate",pi);
}
static void menage_maj(){ for(int i=0;i<90&&!g_fin;i++){ std::error_code e; bool v=fs::exists(a_cote(L".ancien"),e), n=!g_maj_va&&fs::exists(a_cote(L".nouveau"),e); if(!v&&!n) return; if(v) fs::remove(a_cote(L".ancien"),e); if(n) fs::remove(a_cote(L".nouveau"),e); Sleep(1000); } }

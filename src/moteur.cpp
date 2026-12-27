// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
// Moteur de transcription : un processus séparé, piloté par stdin/stdout.
// Entrée  : [u32 id][u32 0][u32 nTexte][u32 nEch][texte utf-8][int16 16 kHz mono]
//           texte : « langues possibles;dernière langue entendue », puis un retour à la ligne et le vocabulaire. Exemple : fr,en;fr. « * » : toutes
// Sortie  : une ligne JSON par segment.
#include "whisper.h"
#include "json.hpp"
#include "ggml-backend.h"
#ifdef _WIN32
#include "util.h"
bool vulkan_present();
#endif
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <thread>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#endif
using json = nlohmann::json;

static FILE* ouvrir_utf8(const std::string& p){
#ifdef _WIN32
  return _wfopen(w16(p).c_str(),L"rb");
#else
  return fopen(p.c_str(),"rb");
#endif
}
static bool lire(void* p, size_t n){ return fread(p,1,n,stdin)==n; }
static void dire(const json& j){ std::string s=j.dump(-1,' ',false,json::error_handler_t::replace); s+="\n"; fwrite(s.data(),1,s.size(),stdout); fflush(stdout); }

int moteur_main(const std::string& modele, bool gpu){
#ifdef _WIN32
  _setmode(_fileno(stdin),_O_BINARY); _setmode(_fileno(stdout),_O_BINARY);
  SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
  if(gpu&&!vulkan_present()) gpu=false;
  if(!gpu) _putenv("GGML_DISABLE_VULKAN=1");
#endif
  auto cp=whisper_context_default_params(); cp.use_gpu=gpu; cp.flash_attn=true;
  whisper_context* ctx=nullptr;
  { FILE* fm=ouvrir_utf8(modele);
    if(fm){ whisper_model_loader l{}; l.context=fm;
      l.read=[](void* c,void* o,size_t n)->size_t{ return fread(o,1,n,(FILE*)c); };
      l.eof=[](void* c)->bool{ int k=fgetc((FILE*)c); if(k==EOF) return true; ungetc(k,(FILE*)c); return false; };
      l.close=[](void* c){ fclose((FILE*)c); };
      ctx=whisper_init_with_params(&l,cp); } }
  if(!ctx){ dire({{"etat","erreur"},{"detail","modele"}}); return 2; }
  int nth=std::max(2,std::min(8,(int)std::thread::hardware_concurrency()/2));
  bool surGpu=false;
  surGpu=gpu && (ggml_backend_dev_by_type(GGML_BACKEND_DEVICE_TYPE_GPU)||ggml_backend_dev_by_type(GGML_BACKEND_DEVICE_TYPE_IGPU));
  const int idFr=whisper_lang_id("fr"), idEn=whisper_lang_id("en"), nL=whisper_lang_max_id()+1;
  { // premier passage à vide : prépare le GPU pour que la première phrase ne traîne pas
    std::vector<float> z(16000,0.f); auto p=whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
    p.print_progress=p.print_realtime=p.print_timestamps=p.print_special=false; p.language="en"; p.n_threads=nth; p.single_segment=true; p.max_tokens=4;
    if(whisper_full(ctx,p,z.data(),(int)z.size())!=0){ dire({{"etat","erreur"},{"detail","calcul"}}); return 3; }
  }
  dire({{"etat","pret"},{"gpu",surGpu}});
  uint32_t h[4];
  while(lire(h,sizeof h)){
    if(h[2]>20000||h[3]>16000*60) return 4;
    std::string voc(h[2],0); std::vector<int16_t> s(h[3]);
    if(h[2]&&!lire(&voc[0],h[2])) break;
    if(h[3]&&!lire(s.data(),h[3]*2)) break;
    const int marge=16000*3/10;
    std::vector<float> f((size_t)std::max<int>((int)s.size()+2*marge,16000*5/4),0.f);
    for(size_t i=0;i<s.size();i++) f[marge+i]=s[i]/32768.f;
    std::string choix=voc.substr(0,voc.find('\n')), avant; voc=voc.find('\n')==std::string::npos?"":voc.substr(voc.find('\n')+1);
    if(size_t v=choix.find(';'); v!=std::string::npos){ avant=choix.substr(v+1); choix.resize(v); }
    std::vector<int> L; for(size_t a=0;a<choix.size();){ size_t b=std::min(choix.find(',',a),choix.size()); int l=whisper_lang_id(choix.substr(a,b-a).c_str()); if(l>=0&&std::find(L.begin(),L.end(),l)==L.end()) L.push_back(l); a=b+1; }
    if(L.empty()) for(int l=0;l<nL;l++) L.push_back(l);
    int lang=L[0]; float conf=1.f;
    if(L.size()>1){
      const int derniere=avant.empty()?-1:whisper_lang_id(avant.c_str()); if(derniere>=0&&std::find(L.begin(),L.end(),derniere)!=L.end()) lang=derniere;
      std::vector<float> pr(nL,0.f);
      if(whisper_pcm_to_mel(ctx,f.data(),(int)f.size(),nth)==0 && whisper_lang_auto_detect(ctx,0,nth,pr.data())>=0){
        // une phrase très courte ne suffit pas à changer de langue, surtout s'il y en a beaucoup de possibles
        float poids=s.size()<16000*3/2?(L.size()>3?10.f:4.f):1.5f, max=-1.f, total=0.f;
        for(int l:L){ float x=(pr[l]+1e-6f)*(l==derniere?poids:1.f); total+=x; if(x>max){ max=x; lang=l; } }
        conf=max/total;
      }
    }
    auto p=whisper_full_default_params(surGpu?WHISPER_SAMPLING_BEAM_SEARCH:WHISPER_SAMPLING_GREEDY);
    p.print_progress=p.print_realtime=p.print_timestamps=p.print_special=false;
    p.n_threads=nth; p.language=whisper_lang_str(lang); p.translate=false; p.no_context=true; p.no_timestamps=true;
    p.suppress_blank=true; p.suppress_nst=true; p.beam_search.beam_size=5; p.greedy.best_of=2;
    std::string amorce;
    if(!voc.empty()) amorce=(lang==idFr?"On parle de ":lang==idEn?"We are talking about ":"")+voc+".";
    p.initial_prompt=amorce.empty()?nullptr:amorce.c_str();
    json r={{"id",h[0]}};
    if(whisper_full(ctx,p,f.data(),(int)f.size())!=0){ r["echec"]=true; dire(r); continue; }
    std::string t; float nsp=0; double lp=0; int nt=0; int ns=whisper_full_n_segments(ctx);
    for(int i=0;i<ns;i++){
      t+=whisper_full_get_segment_text(ctx,i); nsp=std::max(nsp,whisper_full_get_segment_no_speech_prob(ctx,i));
      int n=whisper_full_n_tokens(ctx,i); for(int k=0;k<n;k++){ auto d=whisper_full_get_token_data(ctx,i,k); if(d.id<whisper_token_eot(ctx)){ lp+=d.plog; nt++; } }
    }
    r["texte"]=t; r["langue"]=whisper_lang_str(lang); r["conf"]=conf; r["vide"]=nsp; r["score"]=nt?lp/nt:-9.0;
    dire(r);
  }
  whisper_free(ctx); return 0;
}
#ifdef MOTEUR_SEUL
int main(int c,char**v){ return moteur_main(v[1],c<3); }
#endif

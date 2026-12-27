// Parlote, Copyright (C) 2026 RahWo2. SPDX-License-Identifier: GPL-3.0-or-later
#include <winsock2.h>
#include <windows.h>
#include <initguid.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <functiondiscoverykeys_devpkey.h>
#include <tlhelp32.h>
#include <cmath>
#include <cstring>
#include <map>
#include "audio.h"
#include "util.h"

DEFINE_GUID(IID_AgileObject_,0x94ea2b94,0xe9cc,0x49e0,0xc0,0xff,0xee,0x64,0xca,0x8f,0x5b,0x90);

// Structures d'audioclientactivationparams.h, absentes de MinGW
struct ParamBoucle { DWORD pid; int mode; };          // mode 0 : le processus et ses enfants
struct ParamActivation { int type; ParamBoucle b; };  // type 1 : boucle audio d'un processus
typedef HRESULT (WINAPI *FnActiver)(LPCWSTR,REFIID,PROPVARIANT*,IActivateAudioInterfaceCompletionHandler*,IActivateAudioInterfaceAsyncOperation**);

struct Attente : IActivateAudioInterfaceCompletionHandler {
  LONG n=1; HANDLE fini=CreateEventW(nullptr,TRUE,FALSE,nullptr); HRESULT hr=E_FAIL; IAudioClient* client=nullptr;
  virtual ~Attente(){ if(client) client->Release(); CloseHandle(fini); }
  ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&n); }
  ULONG STDMETHODCALLTYPE Release() override { LONG r=InterlockedDecrement(&n); if(!r) delete this; return r; }
  HRESULT STDMETHODCALLTYPE QueryInterface(REFIID i,void** o) override {
    if(IsEqualGUID(i,IID_IUnknown)||IsEqualGUID(i,IID_IActivateAudioInterfaceCompletionHandler)||IsEqualGUID(i,IID_AgileObject_)){ *o=static_cast<IActivateAudioInterfaceCompletionHandler*>(this); AddRef(); return S_OK; }
    *o=nullptr; return E_NOINTERFACE;
  }
  HRESULT STDMETHODCALLTYPE ActivateCompleted(IActivateAudioInterfaceAsyncOperation* op) override {
    IUnknown* u=nullptr; HRESULT r=E_FAIL; HRESULT h=op->GetActivateResult(&r,&u);
    hr=FAILED(h)?h:r; if(SUCCEEDED(hr)&&u) hr=u->QueryInterface(IID_IAudioClient,(void**)&client); if(u) u->Release();
    SetEvent(fini); return S_OK;
  }
};

static IAudioClient* activer_processus(DWORD pid){
  static FnActiver f=(FnActiver)(void*)GetProcAddress(LoadLibraryW(L"mmdevapi.dll"),"ActivateAudioInterfaceAsync");
  if(!f) return nullptr;
  ParamActivation p{1,{pid,0}}; PROPVARIANT v; memset(&v,0,sizeof v); v.vt=VT_BLOB; v.blob.cbSize=sizeof p; v.blob.pBlobData=(BYTE*)&p;
  Attente* a=new Attente; IActivateAudioInterfaceAsyncOperation* op=nullptr; IAudioClient* c=nullptr;
  HRESULT h=f(L"VAD\\Process_Loopback",IID_IAudioClient,&v,a,&op);
  if(SUCCEEDED(h) && WaitForSingleObject(a->fini,4000)==WAIT_OBJECT_0 && SUCCEEDED(a->hr)){ c=a->client; if(c) c->AddRef(); }
  else journal("isolation de Discord refusee : %08lx / %08lx",(unsigned long)h,(unsigned long)a->hr);
  if(op) op->Release(); a->Release(); return c;
}

unsigned long trouver_discord(){
  static const wchar_t* noms[]={L"Discord.exe",L"DiscordPTB.exe",L"DiscordCanary.exe",L"Vesktop.exe"};
  HANDLE s=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0); if(s==INVALID_HANDLE_VALUE) return 0;
  std::map<DWORD,DWORD> parent; PROCESSENTRY32W e; e.dwSize=sizeof e;
  for(BOOL ok=Process32FirstW(s,&e);ok;ok=Process32NextW(s,&e)) for(auto n:noms) if(!_wcsicmp(n,e.szExeFile)) parent[e.th32ProcessID]=e.th32ParentProcessID;
  CloseHandle(s);
  // la racine est le processus Discord dont le parent n'est pas Discord ; on garde celle qui a le plus d'enfants
  DWORD best=0; int nb=-1;
  for(auto&p:parent) if(!parent.count(p.second)){ int c=0; for(auto&q:parent) if(q.second==p.first) c++; if(c>nb){ nb=c; best=p.first; } }
  return best;
}

std::vector<Micro> lister_micros(){
  std::vector<Micro> r; HRESULT co=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
  IMMDeviceEnumerator* en=nullptr; IMMDeviceCollection* c=nullptr;
  if(SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,__uuidof(IMMDeviceEnumerator),(void**)&en)) && SUCCEEDED(en->EnumAudioEndpoints(eCapture,DEVICE_STATE_ACTIVE,&c))){
    UINT n=0; c->GetCount(&n);
    for(UINT i=0;i<n;i++){ IMMDevice* d=nullptr; if(FAILED(c->Item(i,&d))) continue; LPWSTR id=nullptr; IPropertyStore* ps=nullptr; Micro m;
      if(SUCCEEDED(d->GetId(&id))){ m.id=u8(id); CoTaskMemFree(id); }
      if(SUCCEEDED(d->OpenPropertyStore(STGM_READ,&ps))){ PROPVARIANT v; PropVariantInit(&v); if(SUCCEEDED(ps->GetValue(PKEY_Device_FriendlyName,&v))&&v.vt==VT_LPWSTR) m.nom=u8(v.pwszVal); PropVariantClear(&v); ps->Release(); }
      d->Release(); if(!m.id.empty()) r.push_back(m); }
    c->Release();
  }
  if(en) en->Release(); if(SUCCEEDED(co)) CoUninitialize(); return r;
}

// 48 kHz stéréo -> 16 kHz mono : filtre passe-bas puis un échantillon sur trois
struct Reduire {
  static const int N=63; float h[N]; std::vector<float> q; size_t pos=0; std::vector<int16_t> out;
  Reduire(){ double s=0; for(int i=0;i<N;i++){ double x=i-(N-1)/2.0, c=7300.0/48000*2; double v=x==0?c:sin(M_PI*c*x)/(M_PI*x); v*=0.54-0.46*cos(2*M_PI*i/(N-1)); h[i]=v; s+=v; } for(auto&v:h) v/=s; q.assign(N-1,0.f); }
  void ajouter(const int16_t* p,size_t n){
    for(size_t i=0;i<n;i++) q.push_back(p?(p[2*i]+p[2*i+1])*0.5f:0.f);
    out.clear(); while(pos+N<=q.size()){ float a=0; for(int k=0;k<N;k++) a+=q[pos+k]*h[k]; out.push_back((int16_t)std::max(-32768.f,std::min(32767.f,a))); pos+=3; }
    size_t d=std::min(pos,q.size()); q.erase(q.begin(),q.begin()+d); pos-=d;
  }
};

void Capture::lancer(Genre g,const std::string& micro){ arreter(); stop=false; fil=std::thread([=,this]{ boucle(g,micro); }); }
void Capture::arreter(){ stop=true; if(fil.joinable()) fil.join(); }

void Capture::boucle(Genre genre,std::string micro){
  CoInitializeEx(nullptr,COINIT_MULTITHREADED);
  auto dormir=[&](int ms){ for(int i=0;i<ms&&!stop;i+=50) Sleep(50); };
  std::string dernier; auto dit=[&](const char* s){ if(dernier!=s){ dernier=s; if(etat) etat(s); } };
  int refus=0;
  while(!stop){
    IAudioClient* c=nullptr; IAudioCaptureClient* cap=nullptr; HANDLE ev=nullptr; HRESULT hr=S_OK; DWORD pid=0; bool isole=false; const char* bon="ok";
    WAVEFORMATEX f{}; f.wFormatTag=WAVE_FORMAT_PCM; f.nChannels=2; f.nSamplesPerSec=48000; f.wBitsPerSample=16; f.nBlockAlign=4; f.nAvgBytesPerSec=192000;
    if(genre==DISCORD){
      pid=trouver_discord(); if(!pid){ dit("attente_discord"); dormir(1500); continue; }
      if(refus<3){ c=activer_processus(pid); isole=c!=nullptr; if(!c){ refus++; dormir(400); continue; } }
      else bon="repli";
    }
    if(!c){
      IMMDeviceEnumerator* en=nullptr; IMMDevice* d=nullptr;
      hr=CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,__uuidof(IMMDeviceEnumerator),(void**)&en);
      if(SUCCEEDED(hr)&&genre==MICRO){ if(!micro.empty()) en->GetDevice(w16(micro).c_str(),&d); if(!d) hr=en->GetDefaultAudioEndpoint(eCapture,eCommunications,&d); }
      else if(SUCCEEDED(hr)) hr=en->GetDefaultAudioEndpoint(eRender,eConsole,&d);
      if(d) hr=d->Activate(__uuidof(IAudioClient),CLSCTX_ALL,nullptr,(void**)&c);
      if(d) d->Release(); if(en) en->Release();
    }
    if(c){
      if(isole) hr=c->Initialize(AUDCLNT_SHAREMODE_SHARED,AUDCLNT_STREAMFLAGS_LOOPBACK|AUDCLNT_STREAMFLAGS_EVENTCALLBACK|(refus==1?AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM:0),200000,0,&f,nullptr);
      else hr=c->Initialize(AUDCLNT_SHAREMODE_SHARED,(genre==MICRO?0:AUDCLNT_STREAMFLAGS_LOOPBACK)|AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM|AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,2000000,0,&f,nullptr);
      if(SUCCEEDED(hr)&&isole){ ev=CreateEventW(nullptr,FALSE,FALSE,nullptr); hr=c->SetEventHandle(ev); }
      if(SUCCEEDED(hr)) hr=c->GetService(__uuidof(IAudioCaptureClient),(void**)&cap);
      if(SUCCEEDED(hr)) hr=c->Start();
    }
    if(FAILED(hr)||!cap){
      journal("ouverture audio %d : %08lx",(int)genre,(unsigned long)hr);
      if(isole) refus++;
      if(cap) cap->Release(); if(c) c->Release(); if(ev) CloseHandle(ev);
      if(!isole) dit("erreur"); dormir(1500); continue;
    }
    dit(bon); if(isole) refus=0; Reduire red; HANDLE proc=pid?OpenProcess(SYNCHRONIZE,FALSE,pid):nullptr;
    while(!stop){
      if(ev) WaitForSingleObject(ev,100); else Sleep(20);
      UINT32 n=0; hr=cap->GetNextPacketSize(&n);
      while(SUCCEEDED(hr)&&n){
        BYTE* p; UINT32 k; DWORD fl; hr=cap->GetBuffer(&p,&k,&fl,nullptr,nullptr); if(FAILED(hr)) break;
        red.ajouter((fl&AUDCLNT_BUFFERFLAGS_SILENT)?nullptr:(const int16_t*)p,k); cap->ReleaseBuffer(k);
        if(!red.out.empty()) sortie(red.out.data(),red.out.size());
        hr=cap->GetNextPacketSize(&n);
      }
      if(FAILED(hr)){ journal("flux audio %d perdu : %08lx",(int)genre,(unsigned long)hr); break; }
      if(proc&&WaitForSingleObject(proc,0)==WAIT_OBJECT_0) break; // Discord fermé : on attend qu'il revienne
    }
    c->Stop(); cap->Release(); c->Release(); if(ev) CloseHandle(ev); if(proc) CloseHandle(proc);
    if(!stop) dormir(500);
  }
  CoUninitialize();
}

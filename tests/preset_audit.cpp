#include "../plugins/AjavWT2/src/Engine.h"
#include <cstdio>
#include <iostream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <chrono>
#include <set>
#include <cstring>
using namespace ajav;
static void wav(const std::string& path,const std::vector<float>& l,const std::vector<float>& r){
 std::ofstream f(path,std::ios::binary);auto u16=[&](uint16_t x){char b[2]={char(x),char(x>>8)};f.write(b,2);};
 auto u32=[&](uint32_t x){char b[4]={char(x),char(x>>8),char(x>>16),char(x>>24)};f.write(b,4);};
 f.write("RIFF",4);u32(36+uint32_t(l.size()*4));f.write("WAVEfmt ",8);u32(16);u16(1);u16(2);u32(44100);u32(176400);u16(4);u16(16);f.write("data",4);u32(uint32_t(l.size()*4));
 for(size_t i=0;i<l.size();++i){u16(uint16_t(int16_t(std::round(clamp(l[i],-1,1)*32767))));u16(uint16_t(int16_t(std::round(clamp(r[i],-1,1)*32767))));}
}
int main(int argc,char** argv){
 Engine e;e.prepare(44100);int id,bass,n=0,fail=0;float lo=1,hi=0;
 std::vector<std::array<float,Count>> sounds;
 std::set<uint64_t> sigs;
 std::vector<float> l(11025),r(l.size());
 auto start=std::chrono::steady_clock::now();
 while(std::cin>>id>>bass){for(float& v:e.p)if(!(std::cin>>v))return 2;sounds.push_back(e.p);e.reset();e.update(138);e.noteOn(bass?36:60,0,112);
  e.render(l.data(),r.data(),8820);e.noteOff(bass?36:60,0);e.render(l.data()+8820,r.data()+8820,2205);
  float peak=0;double sum=0;bool finite=true;uint64_t h=1469598103934665603ull;
  for(size_t i=0;i<l.size();++i){finite &= std::isfinite(l[i])&&std::isfinite(r[i]);peak=std::max(peak,std::max(std::abs(l[i]),std::abs(r[i])));sum+=l[i]*l[i]+r[i]*r[i];
   int16_t v=int16_t(std::round(l[i]*30000));h^=uint16_t(v);h*=1099511628211ull;}
  sigs.insert(h);lo=std::min(lo,peak);hi=std::max(hi,peak);++n;
  if(!finite||peak<.001f||peak>=1||sum<=0){std::fprintf(stderr,"FAIL preset %d peak %g\n",id,peak);++fail;}
 }
 auto secs=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
 std::printf("Played %d presets, %d failures, %zu distinct rendered fingerprints, peak range %.2f to %.2f dBFS, %.2f s desktop render\n",n,fail,sigs.size(),20*std::log10(lo),20*std::log10(hi),secs);
 if(n!=1280||fail||sigs.size()<1250)return 1;
 // Worst-case 16 voices, 5 unison layers on all oscillators, live modulation + effects.
 e.p=sounds.front();e.p[Poly]=16;e.p[ALevel]=e.p[BLevel]=e.p[CLevel]=90;e.p[AUni]=e.p[BUni]=e.p[CUni]=5;e.p[ALevel]=e.p[BLevel]=e.p[CLevel]=80;e.p[LDepth]=70;e.p[L2Depth]=50;e.p[Dist]=20;e.p[Verb]=32;e.reset();e.update(138);
 for(int i=0;i<16;++i)e.noteOn(42+i,0,127);
 l.resize(44100);r.resize(44100);start=std::chrono::steady_clock::now();e.render(l.data(),r.data(),44100);secs=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();
 float peak=0;for(float v:l){if(!std::isfinite(v))return 3;peak=std::max(peak,std::abs(v));}
 std::printf("240 active oscillator lanes: %.3f s per 1 s, peak %.2f dBFS (desktop, not MPC benchmark)\n",secs,20*std::log10(peak));
 if(argc>1){std::filesystem::create_directories(argv[1]);const int demos[]={0,64,192,320,416,544,640,736,800,864,992,1088,1184};const char* names[]={"01-sunday-glass","02-velvet-tines","03-atlanta-crystal","04-bamboo-bounce","05-guitar-smoke","06-memphis-stab","07-velvet-ensemble","08-chapel-voices","09-air-flute","10-southern-glide","11-smoke-horizon","12-sub-foundation","13-rubber-bounce"};
  constexpr int block=2205;for(int j=0;j<13;++j){e.reset();e.p=sounds[demos[j]];e.update(140);l.assign(44100*4,0);r=l;bool low=j>=11;int notes[4][3]={{60,63,67},{56,60,63},{58,62,65},{55,58,62}};int prev[3]={-1,-1,-1};
   for(int k=0;k<80;++k){if(k%10==0){for(int v:prev)if(v>=0)e.noteOff(v,0);int chord=(k/20)%4;
     if(low){prev[0]=notes[chord][0]-24;e.noteOn(prev[0],0,112);prev[1]=prev[2]=-1;}
     else {for(int i=0;i<3;++i){prev[i]=notes[chord][i];if(e.p[Poly]>1||i==0)e.noteOn(prev[i],0,100-i*6);}}
    }else if(k%10==7){for(int v:prev)if(v>=0)e.noteOff(v,0);}
    e.render(l.data()+k*block,r.data()+k*block,block);}
   wav(std::string(argv[1])+"/"+names[j]+".wav",l,r);
  }}
 return 0;
}

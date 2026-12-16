#pragma once
#include "WaveBank.h"
#include <array>
#include <cstdint>
namespace ajav {
constexpr int Voices=16,MaxUni=5;
enum P {Vol, Poly, Glide, Bend, Sub, Noise, PitchDrop, DropTime,
 ATable, APos, ALevel, AOct, ASemi, ADet, AUni, APan, AWarp, AMode,
 BTable, BPos, BLevel, BOct, BSemi, BDet, BUni, BPan, BWarp, BMode,
 CTable, CPos, CLevel, COct, CSemi, CDet, CUni, CPan, CWarp, CMode,
 Cut, Res, Filter, Drive, KeyTrack, FEnv, Cut2, Res2, Filter2, F2Mix,
 Attack, Decay, Sustain, Release, FAttack,FDecay,FSustain,FRelease,
 LRate,LShape,LDepth,LTarget,L2Rate,L2Shape,L2Depth,L2Target, LSync,
 MacroTone,MacroMotion,MacroSpace,MacroPunch,Chorus,DelayMix,DelayTime,Feedback,Verb,Width,Dist,Comp, Count};
struct Env{
 float x=0;int stage=0;void on(){stage=1;}void off(){if(stage)stage=4;}
 float tick(float a,float d,float s,float r){
  if(stage==1){x+=a;if(x>=1){x=1;stage=2;}}
  else if(stage==2){x+=(s-x)*d;if(std::abs(x-s)<.0005f){stage=3;x=s;}}
  else if(stage==3){x+=(s-x)*.005f;}else if(stage==4){x-=x*r;if(x<.00005f){x=0;stage=0;}}
  return x;
 }};
struct SVF{float ic1=0,ic2=0;float tick(float x,float g,float k,int mode){
 float a=1/(1+g*(g+k)),v1=a*(ic1+g*(x-ic2)),v2=ic2+g*v1;ic1=2*v1-ic1;ic2=2*v2-ic2;
 float hi=x-k*v1-v2;switch(mode){case 0:return v2;case 1:return hi;case 2:return v1;case 3:return hi+v2;default:return x;}
}};
struct Voice{int note=-1,chan=0;bool held=false;unsigned seq=0; float vel=0,pitch=60,age=0,drop=0,subphase=0;
 Env amp,fil;SVF f1[2],f2[2];float phase[3][MaxUni]{};float inc[3][MaxUni]{},pan[3][MaxUni]{};int mip[3][MaxUni]{};
 float gain[3]{},pos[3]{},warp[3]{},g1=.1f,g2=.1f,subinc=0,lfPitch=0;};
struct Engine{
 const Bank& bank=Bank::shared();std::array<float,Count> p{};std::array<Voice,Voices> vs{};
 std::array<float,16> bends{};std::array<bool,16> pedal{};unsigned serial=0,rng=12345;
 float rate=44100,inv=1/44100.f,phase1=0,phase2=0,master=0,wheel=0;
 float a=.1f,d=.1f,s=.7f,r=.1f,fa=.1f,fd=.1f,fs=.4f,fr=.1f,glide=1,lf1=0,lf2=0,subgain=0,ngain=0,vold=0;
 float drv=0,dist=0,cm=0,verb=0,dm=0,chor=0,feed=0,width=1;int dt=1,wi=0; unsigned ctrl=0;
 std::vector<float> dl,dr,rl,rr;int rp=0;float fbL=0,fbR=0,tempo=120;
 void prepare(float sr){rate=std::max(8000.f,sr);inv=1/rate;dl.assign(size_t(rate*2.1f)+1,0);dr=dl;rl.assign(size_t(rate*.15f)+1,0);rr=rl;reset();}
 void reset(){vs={};bends={};pedal={};phase1=phase2=0;wi=rp=0;ctrl=0;fbL=fbR=0;master=0;wheel=0;serial=0;std::fill(dl.begin(),dl.end(),0);std::fill(dr.begin(),dr.end(),0);std::fill(rl.begin(),rl.end(),0);std::fill(rr.begin(),rr.end(),0);}
 float rand(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return float(rng&0xffffff)/8388608.f-1.f;}
 static float hz(float n){return 440.f*std::exp2((n-69)/12);}
 float coeff(float ms){return 1-std::exp(-6.f*1000.f*inv/std::max(.5f,ms));}
 static float shape(float t,int mode){switch(mode){case 1:return 1-4*std::abs(t-.5f);case 2:return t*2-1;case 3:return t<.5f?1.f:-1.f;case 4:return 1-t*2;default:{float x=t<.25f?4*t:t<.75f?2-4*t:4*t-4;return x*(1.5f-.5f*x*x);}}}
 void update(float bpm){
  tempo=clamp(bpm,30,300);a=1000*inv/std::max(.5f,p[Attack]);d=coeff(p[Decay]);s=p[Sustain]*.01f;r=coeff(p[Release]);
  fa=1000*inv/std::max(.5f,p[FAttack]);fd=coeff(p[FDecay]);fs=p[FSustain]*.01f;fr=coeff(p[FRelease]);
  glide=p[Glide]<1?1:coeff(p[Glide]*4);subgain=p[Sub]*.01f*.6f;ngain=p[Noise]*.0007f;drv=p[Drive]*.01f;
  vold=std::pow(10.f,p[Vol]/20.f)*1.15f;lf1=p[LRate]*inv;lf2=p[L2Rate]*inv;if(p[LSync]>.5f){lf1*=tempo/60;lf2*=tempo/60;}
  dm=p[DelayMix]*.01f;feed=p[Feedback]*.009f;dt=std::clamp(int(p[DelayTime]*rate*.001f),1,int(dl.size())-1);
  verb=clamp(p[Verb]*.01f+p[MacroSpace]*.002f);chor=p[Chorus]*.01f;dist=p[Dist]*.01f;cm=p[Comp]*.01f;width=p[Width]*.01f;
 }
 void noteOn(int n,int ch,int velocity){
  int maxv=std::clamp(int(p[Poly]),1,Voices),i=0;
  if(maxv==1&&vs[0].amp.stage&&p[Glide]>1){auto& v=vs[0];v.note=n;v.chan=ch;v.vel=velocity/127.f;v.held=true;v.seq=++serial;return;}
  for(int k=0;k<maxv;++k){if(!vs[k].amp.stage){i=k;break;}if(vs[k].amp.x<vs[i].amp.x || (vs[k].amp.x==vs[i].amp.x&&vs[k].seq<vs[i].seq))i=k;}
  Voice& v=vs[i];v=Voice{};v.note=n;v.pitch=float(n);v.vel=velocity/127.f;v.chan=ch;v.held=true;v.seq=++serial;v.amp.on();v.fil.on();v.drop=p[PitchDrop];
  for(int o=0;o<3;++o)for(int j=0;j<MaxUni;++j)v.phase[o][j]=j==0?0:float(j)*.173f; 
 }
 void noteOff(int n,int ch){for(auto& v:vs)if(v.note==n&&v.chan==ch){v.held=false;if(!pedal[ch]){v.amp.off();v.fil.off();}}}
 void midi(int status,int x,int y){int ch=status&15;switch(status&240){case 144:if(y)noteOn(x,ch,y);else noteOff(x,ch);break;case 128:noteOff(x,ch);break;
 case 224:bends[ch]=((x+128*y)-8192)/8192.f;break;case 176:if(x==1)wheel=y/127.f;else if(x==64){pedal[ch]=y>=64;if(!pedal[ch])for(auto& v:vs)if(v.chan==ch&&!v.held){v.amp.off();v.fil.off();}}
 else if(x==123||x==120){for(auto& v:vs)if(v.chan==ch){v.held=false;v.amp.off();v.fil.off();}}break;}}
 void control(Voice& v){
  float l1=shape(phase1,int(p[LShape]))*p[LDepth]*.01f,l2=shape(phase2,int(p[L2Shape]))*p[L2Depth]*.01f;
  float mod[6]{};mod[std::clamp(int(p[LTarget]),0,5)]+=l1;mod[std::clamp(int(p[L2Target]),0,5)]+=l2;
  v.pitch+=(float(v.note)-v.pitch)*std::min(1.f,glide*16);
  if(v.age>0)v.drop*=std::exp(-16*inv*1000.f/std::max(1.f,p[DropTime]));
  float note=v.pitch+bends[v.chan]*p[Bend]+v.drop+mod[4]*2+wheel*shape(phase1,0)*.25f;
  v.subinc=hz(note-12)*inv;
  for(int o=0;o<3;++o){int b=ATable+o*10;int u=std::clamp(int(p[b+6]),1,MaxUni);
   v.gain[o]=p[b+2]*.01f/std::sqrt(float(u));v.pos[o]=clamp(p[b+1]*.01f+mod[o]*.5f+p[MacroMotion]*.003f);
   v.warp[o]=clamp(p[b+8]*.01f+p[MacroPunch]*.001f);for(int j=0;j<u;++j){
    float spread=u==1?0:2.f*j/(u-1)-1;float pitch=note+12*p[b+3]+p[b+4]+spread*p[b+5]*.01f;
    float step=clamp(hz(pitch)*inv,.00001f,.49f);v.inc[o][j]=step;
    float harmon=.45f/step;int m=0;while(m<M-1&&float(128>>m)>harmon)++m;
    if(p[b+9]>0.5f&&m<M-1)++m;v.mip[o][j]=m;v.pan[o][j]=clamp(p[b+7]*.01f+spread*.55f*width,-1,1);
   }}
  float cut=clamp(p[Cut]*std::exp2(p[FEnv]*.035f*v.fil.x+(v.note-60)*p[KeyTrack]*.000833f+mod[3]*3+p[MacroTone]*.018f),20,rate*.43f);
  v.g1=std::tan(pi*cut*inv);v.g2=std::tan(pi*clamp(p[Cut2],20,rate*.43f)*inv);
 }
 float warpPhase(float ph,float w,int mode){switch(mode){case 1:return ph+w*ph*(1-ph)*2.f;case 2:return ph+w*.2f*shape(ph,0);case 3:return ph*(1+w*2);default:return ph;}}
 void render(float* L,float* R,int n){
  if(dl.empty()){std::fill(L,L+n,0);if(R)std::fill(R,R+n,0);return;}
  const float k1=2.f-p[Res]*.0185f,k2=2.f-p[Res2]*.0185f;
  for(int i=0;i<n;++i){float l=0,rrr=0;phase1+=lf1;phase1-=int(phase1);phase2+=lf2;phase2-=int(phase2);
   bool upd=((ctrl++&15))==0;
   for(auto& v:vs){if(!v.amp.stage)continue;
    float amp=v.amp.tick(a,d,s,r)*v.vel;v.fil.tick(fa,fd,fs,fr);
    if(upd||v.age==0)control(v);
    v.age+=inv;float x=0,y=0;
    for(int o=0;o<3;++o){int b=ATable+o*10; if(v.gain[o]<.0001f)continue; int u=std::clamp(int(p[b+6]),1,MaxUni);
     for(int j=0;j<u;++j){float ph=v.phase[o][j];v.phase[o][j]+=v.inc[o][j];v.phase[o][j]-=int(v.phase[o][j]);
      float z=bank.read(int(p[b]),v.pos[o],v.mip[o][j],warpPhase(ph,v.warp[o],int(p[b+9])))*v.gain[o];
      if(int(p[b+9])==4)z=mix(z,sat(z*(1+8*v.warp[o]))*1.6f,v.warp[o]);
      x+=z*(.5f-.5f*v.pan[o][j]);y+=z*(.5f+.5f*v.pan[o][j]);
     }}
    v.subphase+=v.subinc;v.subphase-=int(v.subphase);float sub=bank.read(0,0,0,v.subphase)*subgain+rand()*ngain;x+=sub;y+=sub;
    int fm=int(p[Filter]),fm2=int(p[Filter2]);float z[2]={x,y};for(int c=0;c<2;++c){
     float q=z[c];q=mix(q,sat(q*(1+drv*5))*1.7f,drv);q=v.f1[c].tick(q,v.g1,k1,fm);
     if(p[F2Mix]>.01f)q=mix(q,v.f2[c].tick(q,v.g2,k2,fm2),p[F2Mix]*.01f);z[c]=q*amp;
    }l+=z[0];rrr+=z[1];
   }
   // Stereo cross-fed echo and short all-pass style diffuse reflections; buffers preallocated.
   master+=(vold-master)*.0015f;float spread=clamp(width,0,2);float mid=(l+rrr)*.5f,side=(l-rrr)*.5f*spread;l=mid+side;rrr=mid-side;
   l=mix(l,sat(l*(1+dist*6))*1.8f,dist);rrr=mix(rrr,sat(rrr*(1+dist*6))*1.8f,dist);
   int sz=int(dl.size()),ix=(wi+sz-dt)%sz;float el=dl[ix],er=dr[ix];dl[wi]=clamp(l+er*feed,-3,3);dr[wi]=clamp(rrr+el*feed,-3,3);
   int ctime=std::clamp(int(rate*(.013f+.004f*shape(phase1,0))),1,sz-1);int ci=(wi+sz-ctime)%sz;
   l=mix(l,(l+dr[ci])*.7f,chor*.65f)+dm*el;rrr=mix(rrr,(rrr+dl[ci])*.7f,chor*.65f)+dm*er;
   wi=(wi+1)%sz;int rs=int(rl.size()),i1=(rp+rs-int(rate*.043f))%rs,i2=(rp+rs-int(rate*.071f))%rs;
   fbL=.72f*fbL+.28f*rl[i1];fbR=.72f*fbR+.28f*rr[i2];rl[rp]=clamp(l+fbR*.64f,-3,3);rr[rp]=clamp(rrr+fbL*.67f,-3,3);rp=(rp+1)%rs;
   l+=verb*fbL*.65f;rrr+=verb*fbR*.65f;
   l*=master;rrr*=master;l=mix(l,sat(l*2.1f)*.91f,cm);rrr=mix(rrr,sat(rrr*2.1f)*.91f,cm);
   auto limit=[](float x){float a=std::abs(x);return a<=.82f?x:std::copysign(.82f+.17f*(a-.82f)/(.17f+a-.82f),x);}; L[i]=limit(l);if(R)R[i]=limit(rrr);
  }
 }
};}

#pragma once
// Original additive wavetable recipes. Every frame uses the same phase convention.
// Mipmap levels remove progressively higher harmonics; interpolation runs in time and frame.
#include <array>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
namespace ajav {
constexpr float pi=3.14159265358979323846f;
constexpr int W=32,F=16,N=512,M=8;
inline float clamp(float x,float a=0,float b=1){return std::max(a,std::min(b,x));}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline float sat(float x){return x/(1.f+std::abs(x));}
inline const std::vector<std::string>& names(){static const std::vector<std::string> n={
 "Pure Motion","Warm Saw","Pulse Shift","Glass Reed","Hollow Tri","Velvet FM","Metal Bell","Bright Brass",
 "Air Keys","Hammer EP","Marimba","Soft Organ","String Bow","Choir Aah","Formant Vowel","Flute Air",
 "Harp Wire","Resonant Pluck","Dark Grit","Acid Fold","Silk Pad","Digital Glass","Vapor","Harmonic Fifth",
 "Octave Split","Brass Stack","Reese","Rubber Bass","808 Core","Broken Pulse","Icy Chime","Crystal Sweep"};return n;}
inline float harmonics(int w,int h,float p){
 float k=float(h),odd=h%2?1.f:0.f,even=1.f-odd, f=1.f/k;
 auto gauss=[](float x,float c,float b){float d=(x-c)/b;return std::exp(-d*d);};
 switch(w){
 case 0:return h==1?1.f:(h==2?p*.13f:(h==3?p*.09f:0));
 case 1:return f*std::pow(.55f+.45f*p,k-1.f);
 case 2:return std::sin(pi*k*(.12f+.37f*p))*f;
 case 3:return odd*f*(.65f+gauss(k,3+8*p,2.1f));
 case 4:return odd*((h%4==1)?1.f:-1.f)*f*f*(1+p*(h==3?3:0));
 case 5:return (h==1?1.f:gauss(k,2+9*p,2+p*4)*.5f*f);
 case 6:return (h==1?.8f:gauss(k,4+14*p,1.2f)*.6f+gauss(k,11+4*p,1.25f)*.33f)*std::pow(.96f,k);
 case 7:return f*(.55f+gauss(k,2+5*p,2.f)*1.4f);
 case 8:return (h==1?1.f:((h==2||h==3||h==7)?p*.22f:0.f))*f;
 case 9:return (h==1?1.f:gauss(k,2+6*p,1.5f)*.6f)*f;
 case 10:return (h==1?1.f:((h==4||h==9)?(.25f+.4f*p):.02f*f));
 case 11:return ((h==1?1.f:0.f)+(h==2?.4f:0)+(h==3?.6f*p:0)+(h==4?.2f:0)+(h==6?.28f*p:0)+(h==8?.15f*p:0));
 case 12:return f*(.4f+.6f*gauss(k,2+7*p,5.f));
 case 13:return (h==1?.6f:gauss(k,3+3*p,1.1f)+gauss(k,10+8*p,2.5f)*.65f)*f;
 case 14:return (h==1?.6f:gauss(k,2+9*p,1.2f)+gauss(k,18-9*p,2.5f)*.7f)*f;
 case 15:return h==1?1.f:(h==2?.26f*p:((h==3||h==5)?.13f:0.f));
 case 16:return f*f*(.5f+.5f*std::sin(k*(.8f+p*2)));
 case 17:return f*gauss(k,1+12*p,4.f);
 case 18:return f*(.9f+odd*.6f*p+even*.3f)*std::pow(.99f,k);
 case 19:return odd*f*(std::sin(k*(.3f+2*p)));
 case 20:return f*f*(.8f+gauss(k,2+10*p,3.f)*2);
 case 21:return (h==1?1.f:gauss(k,7+20*p,2.f)*.6f)*f;
 case 22:return f*(odd*.3f+even*.5f)*std::sin(k*(p*3+.3f));
 case 23:return (h==1?1.f:(h==3?.5f+.2f*p:(h==6?.2f:0.f)));
 case 24:return (h==1?1.f:(h==2?p*.9f:(h==4?.2f*p:0.f)));
 case 25:return f*(1.f+gauss(k,4+p*6,3)*.7f);
 case 26:return f*(.7f+std::sin(k*(1+4*p))*.3f);
 case 27:return (h==1?1.f:(odd*.6f+even*.2f)*f*p);
 case 28:return h==1?1.f:(h<=7?f*p*.55f:0);
 case 29:return odd*f*((h%4==1)?1.f:-1.f)*std::sin(k*(.5f+1.5f*p));
 case 30:return (h==1?.85f:(h==5||h==8||h==13)?.5f*p:0);
 default:return (h==1?.7f:gauss(k,4+20*p,3.f)*.75f)*f;
 }}
class Bank{
 std::vector<float> a;
 size_t idx(int w,int f,int m,int i)const{return (((size_t(w)*F+f)*M+m)*(N+1)+i);}
public:
 Bank():a(size_t(W)*F*M*(N+1)){
  // Precompute shared sine table and spectral contributions; no runtime allocation.
  std::vector<float> basis(129*N);
  for(int h=1;h<=128;++h)for(int i=0;i<N;++i)basis[h*N+i]=std::sin(2*pi*h*i/N);
  for(int w=0;w<W;++w)for(int f=0;f<F;++f){
   float p=float(f)/(F-1);std::array<float,N> accum{};int prev=0;
   for(int m=M-1;m>=0;--m){int cap=128>>m;
    for(int h=prev+1;h<=cap;++h){float amp=harmonics(w,h,p);if(std::abs(amp)<1e-7f)continue;for(int i=0;i<N;++i)accum[i]+=amp*basis[h*N+i];}
    prev=cap;
    // Preserve cross-band fundamental level, avoid changing amplitude when mip changes.
    for(int i=0;i<N;++i)a[idx(w,f,m,i)]=accum[i]*.55f;
    a[idx(w,f,m,N)]=a[idx(w,f,m,0)];
   }
  }
 }
 static const Bank& shared(){static const Bank bank;return bank;}
 float read(int w,float pos,int m,float phase)const{
  w=std::clamp(w,0,W-1);m=std::clamp(m,0,M-1);float z=clamp(pos)*(F-1);int fr=std::min(F-2,int(z));float d=z-fr;
  phase-=std::floor(phase);float x=phase*N;int i=std::min(N-1,int(x));float t=x-i;
  const float* u=&a[idx(w,fr,m,i)];const float* v=&a[idx(w,fr+1,m,i)];return mix(mix(u[0],u[1],t),mix(v[0],v[1],t),d);
 }
};
}

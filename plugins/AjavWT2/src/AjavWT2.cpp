// Native MPC VST2 instrument. Original oscillators -> per-voice dual filters -> stereo effects.
#include "mpc_plugin.h"
#include "Engine.h"
#include <string>
using namespace ajav;
class AjavWT2 final: public mpc::Plugin {
 Engine engine_;
 float meterL_=0,meterR_=0; int telemetrySamples_=0;
 static mpc::PluginInfo info(){
  mpc::PluginInfo i;i.name="AjavWT2";i.vendor="Ajav";i.uniqueId=MPC_FOURCC('A','W','T','2');
  i.version=1000;i.isInstrument=true;i.numInputs=0;i.numOutputs=2;return i;
 }
public:
 AjavWT2():mpc::Plugin(info()){
  using namespace mpc;
  addParam(floatParam("volume","Master",-36,3,-8,"dB",1));
  addParam(intParam("poly","Voices",1,16,8));
  addParam(floatParam("glide","Glide",0,600,0,"ms",0));
  addParam(intParam("bend","Bend Range",0,48,2,"st"));
  addParam(floatParam("sub","Sub Level",0,100,0,"%",0));
  addParam(floatParam("noise","Noise",0,100,0,"%",0));
  addParam(floatParam("pitchdrop","Pitch Drop",0,48,0,"st",1));
  addParam(logParam("droptime","Drop Time",2,150,20,"ms",0));
  for(int n=0;n<3;++n){
   std::string id(1,char('a'+n)),label(1,char('A'+n));
   auto add=[&](auto f){addParam(f);};
   auto s=[&](const char* x){return id+x;};auto l=[&](const char* x){return label+" "+x;};
   add(choiceParam(s("table").c_str(),l("Wave").c_str(),names(),n?8:1));
   add(floatParam(s("pos").c_str(),l("Position").c_str(),0,100,40,"%",0));
   add(floatParam(s("level").c_str(),l("Level").c_str(),0,100,n?0:85,"%",0));
   add(intParam(s("oct").c_str(),l("Octave").c_str(),-3,3,0));
   add(intParam(s("semi").c_str(),l("Semi").c_str(),-12,12,0,"st"));
   add(floatParam(s("det").c_str(),l("Detune").c_str(),0,60,9,"ct",1));
   add(intParam(s("uni").c_str(),l("Unison").c_str(),1,5,1));
   add(floatParam(s("pan").c_str(),l("Pan").c_str(),-100,100,0,"%",0));
   add(floatParam(s("warp").c_str(),l("Warp").c_str(),0,100,0,"%",0));
   add(choiceParam(s("mode").c_str(),l("Warp Mode").c_str(),{"Off","Bend","Phase Mod","Sync","Saturate"},0));
  }
  addParam(logParam("cut","Cutoff",20,18000,6200,"Hz",0));
  addParam(floatParam("res","Resonance",0,100,13,"%",0));
  addParam(choiceParam("filter","Filter Type",{"Low Pass","High Pass","Band Pass","Notch","Bypass"},0));
  addParam(floatParam("drive","Filter Drive",0,100,0,"%",0));
  addParam(floatParam("keytrack","Key Track",0,100,20,"%",0));
  addParam(floatParam("fenv","Filter Env",-100,100,18,"%",0));
  addParam(logParam("cut2","Filter 2 Cut",20,18000,650,"Hz",0));
  addParam(floatParam("res2","Filter 2 Res",0,100,10,"%",0));
  addParam(choiceParam("filter2","Filter 2 Type",{"Low Pass","High Pass","Band Pass","Notch","Bypass"},1));
  addParam(floatParam("f2mix","Filter 2 Mix",0,100,0,"%",0));
  addParam(logParam("attack","Amp Attack",.5,4000,3,"ms",1));
  addParam(logParam("decay","Amp Decay",4,8000,420,"ms",0));
  addParam(floatParam("sustain","Amp Sustain",0,100,72,"%",0));
  addParam(logParam("release","Amp Release",4,8000,230,"ms",0));
  addParam(logParam("fattack","Env Attack",.5,4000,4,"ms",1));
  addParam(logParam("fdecay","Env Decay",4,8000,450,"ms",0));
  addParam(floatParam("fsustain","Env Sustain",0,100,35,"%",0));
  addParam(logParam("frelease","Env Release",4,8000,180,"ms",0));
  for(int n=0;n<2;++n){const char* id=n?"l2":"l";std::string label=n?"LFO 2 ":"LFO 1 ";
   addParam(logParam((std::string(id)+"rate").c_str(),(label+"Rate").c_str(),.05,20,n?.7f:1.3f,"Hz",2));
   addParam(choiceParam((std::string(id)+"shape").c_str(),(label+"Shape").c_str(),{"Sine","Triangle","Ramp Up","Square","Ramp Down"},0));
   addParam(floatParam((std::string(id)+"depth").c_str(),(label+"Depth").c_str(),0,100,0,"%",0));
   addParam(choiceParam((std::string(id)+"target").c_str(),(label+"Target").c_str(),{"A Position","B Position","C Position","Cutoff","Pitch","None"},n?3:0));
  }
  addParam(boolParam("lsync","Tempo Sync",false));
  addParam(floatParam("tone","Tone",-100,100,0,"%",0));
  addParam(floatParam("motion","Motion",0,100,0,"%",0));
  addParam(floatParam("space","Space",0,100,0,"%",0));
  addParam(floatParam("punch","Punch",0,100,0,"%",0));
  addParam(floatParam("chorus","Chorus",0,100,0,"%",0));
  addParam(floatParam("delaymix","Echo Mix",0,100,0,"%",0));
  addParam(logParam("delaytime","Echo Time",20,1800,320,"ms",0));
  addParam(floatParam("feedback","Feedback",0,90,24,"%",0));
  addParam(floatParam("verb","Reverb",0,100,10,"%",0));
  addParam(floatParam("width","Stereo Width",0,200,100,"%",0));
  addParam(floatParam("dist","Distortion",0,100,0,"%",0));
  addParam(floatParam("comp","Compression",0,100,0,"%",0));
  // Read-only telemetry: values are never read by the sound engine or exposed to automation.
  for(const char* id: {"ascan","bscan","cscan"}){
   auto tele=mpc::floatParam(id,id[0]=='a'?"A Scan":id[0]=='b'?"B Scan":"C Scan",0,100,40,"%",0);
   tele.automatable=false;addParam(tele);
  }
  for(const char* id: {"peakl","peakr"}){
   auto tele=mpc::floatParam(id,id[4]=='l'?"Peak L":"Peak R",0,1,0,"",3);
   tele.automatable=false;addParam(tele);
  }
  // MPC .xpl factory banks are the exclusive preset mechanism.
 }
 void prepare(double sr,int) override{engine_.prepare(float(sr));}
 void reset() override{engine_.reset();meterL_=meterR_=0;telemetrySamples_=0;}
 void process(mpc::ProcessContext& ctx) override{
  for(int i=0;i<Count;++i)engine_.p[i]=get(i);
  engine_.update(float(ctx.transport.bpm));
  float* l=ctx.outputs[0];float* r=ctx.numOutputs>1?ctx.outputs[1]:nullptr;int pos=0;
  for(int i=0;i<ctx.numMidiEvents;++i){
   auto& e=ctx.midi[i];int n=std::clamp(e.sampleOffset,pos,ctx.numFrames);
   if(n>pos)engine_.render(l+pos,r?r+pos:nullptr,n-pos);
   engine_.midi(e.data[0],e.data[1]&127,e.data[2]&127);pos=n;
  }
  if(pos<ctx.numFrames)engine_.render(l+pos,r?r+pos:nullptr,ctx.numFrames-pos);
  // Parameter updates are relaxed atomic stores. No host callback, lock, allocation or UI rendering.
  float a=0,b=0;for(int i=0;i<ctx.numFrames;++i){a=std::max(a,std::abs(l[i]));b=std::max(b,std::abs(r?r[i]:l[i]));}
  float fall=std::exp(-float(ctx.numFrames)/(engine_.rate*.18f));
  meterL_=std::max(a,fall*meterL_);meterR_=std::max(b,fall*meterR_);
  auto visible=[](float peak){return clamp((20*std::log10(std::max(peak,1.e-6f))+60)/60);};
  // Refresh at 30 Hz, not audio-block rate. Also allows restored state to settle
  // before publishing fresh diagnostics instead of serialising every instantaneous meter fluctuation.
  telemetrySamples_+=ctx.numFrames;
  int interval=std::max(1,int(engine_.rate/30));
  if(telemetrySamples_>=interval){
    telemetrySamples_%=interval;
  float m[6]{};
  m[std::clamp(int(engine_.p[LTarget]),0,5)]+=Engine::shape(engine_.phase1,int(engine_.p[LShape]))*engine_.p[LDepth]*.01f;
  m[std::clamp(int(engine_.p[L2Target]),0,5)]+=Engine::shape(engine_.phase2,int(engine_.p[L2Shape]))*engine_.p[L2Depth]*.01f;
  for(int o=0;o<3;++o)set(Count+o,100*clamp(engine_.p[APos+10*o]*.01f+m[o]*.5f+engine_.p[MacroMotion]*.003f));
    set(Count+3,visible(meterL_));set(Count+4,visible(meterR_));
  }
 }
};
MPC_PLUGIN_ENTRY(AjavWT2)

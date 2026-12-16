// Actual VST ABI test of DSP-published telemetry through host getParameter.
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <array>
#include <algorithm>
static VstIntPtr host(AEffect*,VstInt32 op,VstInt32,VstIntPtr,void*,float){return op==audioMasterVersion?2400:0;}
using Main=AEffect*(*)(audioMasterCallback);
static void check(bool x,const char* why){if(!x){std::fprintf(stderr,"FAIL %s\n",why);std::exit(1);}}
int main(int argc,char** argv){
 check(argc==2,"plugin path");void* lib=dlopen(argv[1],RTLD_NOW);check(lib,"load");auto main=reinterpret_cast<Main>(dlsym(lib,"VSTPluginMain"));check(main,"entry");auto* e=main(host);check(e&&e->numParams==82,"parameter count");
 auto d=[&](int op,int i=0,VstIntPtr value=0,void* p=nullptr,float f=0){return e->dispatcher(e,op,i,value,p,f);};
 d(effOpen);d(effSetSampleRate,0,0,nullptr,44100);d(effSetBlockSize,0,128);d(effMainsChanged,0,1);
 for(int i=77;i<82;++i)check(!d(effCanBeAutomated,i),"telemetry not automatable");
 // A pos 0.2, motion 0.5 -> published scan 0.35 with no note required.
 e->setParameter(e,9,.2f);e->setParameter(e,66,.5f);
 std::array<float,128> l{},r{};float* o[]={l.data(),r.data()};
 for(int i=0;i<24;++i)e->processReplacing(e,nullptr,o,128);
 float scan=e->getParameter(e,77);check(std::abs(scan-.35f)<.003f,"scan follows parameter plus macro");
 VstMidiEvent n{};n.type=kVstMidiType;n.byteSize=sizeof(n);n.midiData[0]=char(0x90);n.midiData[1]=60;n.midiData[2]=112;
 VstEvents ev{};ev.numEvents=1;ev.events[0]=reinterpret_cast<VstEvent*>(&n);d(effProcessEvents,0,0,&ev);
 float left=0,right=0;for(int i=0;i<36;++i){e->processReplacing(e,nullptr,o,128);left=std::max(left,e->getParameter(e,80));right=std::max(right,e->getParameter(e,81));}
 check(left>.1f&&right>.1f,"audio peak telemetry");
 // A Position is LFO 1 target; depth at maximum. Verify modulation advances live scan.
 e->setParameter(e,58,.8f); // LFO 1 Depth
 float mn=1,mx=0;for(int i=0;i<300;++i){e->processReplacing(e,nullptr,o,128);float s=e->getParameter(e,77);mn=std::min(mn,s);mx=std::max(mx,s);}
 check(mx-mn>.12f,"scan reflects LFO modulation");
 std::printf("PASS 5 non-automatable diagnostics; macro scan %.3f; stereo peak %.3f / %.3f; live scan range %.3f..%.3f\n",scan,left,right,mn,mx);
 d(effMainsChanged,0,0);d(effClose);dlclose(lib);
}

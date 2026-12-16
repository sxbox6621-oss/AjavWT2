#include "../plugins/AjavWT2/src/WaveBank.h"
#include <cstdio>
int main(){const auto& b=ajav::Bank::shared();for(int w=0;w<ajav::W;++w)for(int f=0;f<ajav::F;++f){for(int i=0;i<256;++i)std::printf("%.7f ",b.read(w,float(f)/(ajav::F-1),0,float(i)/255));std::puts("");}}

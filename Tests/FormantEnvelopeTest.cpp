#include "DSP/FormantEnvelope.h"
#include <iostream>
using namespace liberty::pitch;
int main(){for(double sr:{12000.,24000.,48000.}){std::array<float,4096>x{};double u=0,v=0;unsigned state=1234;for(size_t i=0;i<x.size();++i){state=1664525u*state+1013904223u;float noise=float((state>>8)/16777216.0-.5)*.1f;double y=noise+1.6*u-.75*v;v=u;u=y;x[i]=float(y);}Envelope<12> e;if(!e.fit(x.data(),int(x.size())))return 1;double dry=0,res=0,err=0;for(float sample:x){float r=e.residual(sample),y=e.resynth(r);if(!std::isfinite(y)||!std::isfinite(r))return 2;dry+=sample*sample;res+=r*r;err+=(sample-y)*(sample-y);}if(res>=dry*.8||err/dry>1e-8)return 3;std::array<float,512> silent{};if(e.fit(silent.data(),512))return 4;}
 return 0;}
#include "DSP/FormantShift.h"
#include <iostream>
using namespace liberty::pitch;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){
 std::array<float,4096> training{};double u=0,v=0;unsigned rng=1234;double a=2*std::exp(-2*3.141592653589793*100/sr)*std::cos(2*3.141592653589793*1100/sr),b=-std::exp(-4*3.141592653589793*100/sr);
 for(auto& x:training){rng=1664525u*rng+1013904223u;double y=.003*(double(rng>>8)/16777216.-.5)+a*u+b*v;v=u;u=y;x=float(y);}
 for(float ratio:{.85f,1.f,1.15f}){FormantShift f;f.prepare(sr);if(!f.fit(training.data(),int(training.size())))return 1;f.setRatio(ratio);double energy=0;for(int i=0;i<int(sr*.25);++i){float x[2]{training[i%training.size()],training[i%training.size()]};f.process(x,2);if(!std::isfinite(x[0])||std::abs(x[0])>20||std::abs(x[0]-x[1])>1e-5)return 2;if(i>int(sr*.07))energy+=x[0]*x[0];}if(energy<1e-10)return 3;std::cout<<sr<<","<<ratio<<","<<energy<<"\n";}
 }return 0;}
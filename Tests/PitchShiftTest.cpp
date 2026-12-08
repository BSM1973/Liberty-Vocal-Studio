#include "DSP/PitchShift.h"
#include <iostream>
using namespace liberty::pitch;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){
 GrainShift unity;unity.prepare(sr);int delay=int(std::round(unity.referenceDelaySamples()));float max=0;int peak=-1;for(int i=0;i<delay+5;++i){float x[2]{i==0?.5f:0.f,i==0?.5f:0.f};unity.process(x,2);if(!std::isfinite(x[0])||std::abs(x[0]-x[1])>1e-7f)return 1;if(std::abs(x[0])>max){max=std::abs(x[0]);peak=i;}}if(std::abs(peak-delay)>1||max<.24f)return 2;
 for(int block:{32,64,128,256,512})for(float ratio:{.75f,1.25f,1.5f}){GrainShift k;k.prepare(sr);k.setRatio(ratio);double energy=0,steps=0;int crossings=0;float prev=0;int total=int(sr*.6),start=int(sr*.12);
 for(int pos=0;pos<total;pos+=block)for(int i=pos;i<std::min(pos+block,total);++i){float v=.3f*float(std::sin(2*liberty::space::pi*220*i/sr)),x[2]{v,v};k.process(x,2);if(!std::isfinite(x[0])||std::abs(x[0]-x[1])>1e-6f||std::abs(x[0])>.301f)return 3;if(i>start){energy+=x[0]*x[0];++steps;if(prev<=0&&x[0]>0)++crossings;}prev=x[0];}
 double hz=crossings*sr/steps;if(energy/steps<.0005||std::abs(hz-220*ratio)>45){std::cerr<<sr<<","<<ratio<<","<<hz<<"\n";return 4;}
 }}return 0;}
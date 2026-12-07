#include "DSP/eq.h"
using namespace liberty::dsp;
int main(){const float params[]={75.0f,0.0f,-2.0f,0.0f,2.0f,0.0f,2.0f,20000.0f};
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){
 for(int block:{32,64,128,256,512}){
  Kernel k;k.prepare(sr);k.configure(params);
  auto measure=[&](float amplitude,float freq){double sum=0,dry=0;int samples=int(sr*.35);for(int pos=0;pos<samples;pos+=block){k.configure(params);for(int i=pos;i<std::min(pos+block,samples);++i){float s=amplitude*float(std::sin(6.283185307179586*freq*i/sr));float x[2]{s,s};k.process(x,2);if(!std::isfinite(x[0])||std::abs(x[0]-x[1])>1e-6f)return std::array<double,2>{-1,-1};if(i>samples/2){sum+=x[0]*x[0];dry+=s*s;}}}return std::array<double,2>{std::sqrt(sum),std::sqrt(dry)};};
  auto l=measure(.001f,250.f);k.prepare(sr);k.configure(params);auto h=measure(.7f,7500.f);double low=l[0],dryLow=l[1],high=h[0],dryHigh=h[1];if(low<0||high<0)return 4;if(low>dryLow*1.5f||high>dryHigh*2.5f)return 5;
 }
 }return 0;}
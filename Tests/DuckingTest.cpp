#include "DSP/Space_reverb.h"
#include <iostream>
using namespace liberty::space;
int main(){
for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){
 Ducker d;d.prepare(sr);d.configure(-30,18,5,180,25);float g=1;
 for(int i=0;i<int(sr*.08);++i)g=d.process(.001f,1);if(g<.999f)return 1;
 for(int i=0;i<int(sr*.10);++i)g=d.process(.8f,1);if(g<.124f||g>.14f)return 2;
 float at=g;for(int i=0;i<int(sr*.015);++i)g=d.process(0,1);if(std::abs(g-at)>.002f)return 3;
 for(int i=0;i<int(sr*.9);++i)g=d.process(0,1);if(g<.98f)return 4;
 for(int i=0;i<int(sr*.1);++i)g=d.process(.8f,0);if(g<.99f)return 5;
 for(int block:{32,64,128,256,512})for(int ch:{1,2})for(int mode=0;mode<8;++mode){
  reverb::Kernel ducked,plain;ducked.prepare(sr);plain.prepare(sr);ducked.setModel(mode);plain.setModel(mode);
  float a[]={24.0f,1.25f,45.0f,72.0f,48.0f,80.0f,100.0f,40.0f,-30.0f,18.0f,8.0f,250.0f,25.0f},b[13]{};std::copy_n(a,13,b);b[6]=0;
  double dryEnergy=0,duckEnergy=0,afterDry=0,afterDuck=0;int samples=int(sr*.8);
  for(int pos=0;pos<samples;pos+=block){ducked.configure(a);plain.configure(b);for(int i=pos;i<std::min(pos+block,samples);++i){
   float signal=i<int(sr*.35)?.6f*float(std::sin(2*pi*230*i/sr))+.15f*float(std::sin(2*pi*470*i/sr)):0;
   float x[2]{signal,signal},y[2]{signal,signal};ducked.process(x,ch);plain.process(y,ch);
   for(int c=0;c<ch;++c){if(!std::isfinite(x[c])||!std::isfinite(y[c]))return 6;double w=x[c]-signal,v=y[c]-signal;if(i>int(sr*.2)&&i<int(sr*.35)){duckEnergy+=w*w;dryEnergy+=v*v;}if(i>int(sr*.4)){afterDuck+=w*w;afterDry+=v*v;}}
  }}
  if(dryEnergy<1e-10||duckEnergy>dryEnergy*.55||afterDuck>afterDry*1.001)return 7;
 }
}return 0;}
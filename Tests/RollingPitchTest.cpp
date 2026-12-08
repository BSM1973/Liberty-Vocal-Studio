#include "DSP/RollingPitch.h"
#include <iostream>
using namespace liberty::pitch;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(float hz:{82.4069f,110.f,196.f,220.f,440.f,659.255f,880.f}){
 RollingDetector d;d.prepare(sr);int updates=0,correct=0;
 for(int i=0;i<int(sr*.18);++i){float t=float(6.28318530718*hz*i/sr);if(d.push(.5f*std::sin(t)+.12f*std::sin(2*t)+.06f*std::sin(3*t))&&i>int(sr*.08)){++updates;auto e=d.result();if(e.hz>0&&std::abs(1200*std::log2(e.hz/hz))<20&&e.confidence>.8f)++correct;}}
 if(updates<10||correct<updates*.9){std::cerr<<sr<<","<<hz<<","<<correct<<"/"<<updates<<"\n";return 1;}
 for(int i=0;i<int(sr*.2);++i)d.push(0);if(d.result().hz!=0)return 2;
 }return 0;}
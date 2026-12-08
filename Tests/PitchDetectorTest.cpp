#include "DSP/PitchDetector.h"
#include <iostream>
using namespace liberty::pitch;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(float hz:{82.4069f,110.f,196.f,220.f,440.f,659.255f,880.f}){
 Mailbox m;m.prepare(sr);std::array<float,768> x{};double rate=0;bool got=false;
 for(int i=0;i<int(sr*.2);++i){float t=float(6.28318530718*hz*i/sr);m.push(.5f*std::sin(t)+.12f*std::sin(2*t)+.06f*std::sin(3*t));if(m.read(x,rate)){got=true;auto p=detect(x.data(),int(x.size()),rate);if(p.hz<=0||std::abs(1200*std::log2(p.hz/hz))>15||p.confidence<.8f){std::cerr<<sr<<","<<hz<<","<<p.hz<<"\n";return 1;}break;}}
 if(!got)return 2;
 }std::array<float,768> silent{};if(detect(silent.data(),768,12000).hz!=0)return 3;return 0;}
#include "DSP/MidiTargets.h"
#include "DSP/MusicalCorrection.h"
using namespace liberty::pitch;
int main(){MidiTargets t;t.on(1,60);t.on(2,64);if(t.note()!=64)return 1;t.off(1,64);if(t.note()!=64)return 2;t.off(2,64);if(t.note()!=60)return 3;t.clear(1);if(t.note()!=-1)return 4;
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){MusicalCorrection c;c.prepare(sr);float v=0;for(int i=0;i<100;++i)v=c.update(frequency(60),.99f,0,Scale::Major,440,1,5,0,1,int(sr*.005),63);if(std::abs(v-300)>.2f||c.note()!=63)return 5;for(int i=0;i<100;++i)v=c.update(frequency(60),.99f,0,Scale::Major,440,1,5,0,1,int(sr*.005));if(std::abs(v)>.2f||c.note()!=60)return 6;}return 0;}
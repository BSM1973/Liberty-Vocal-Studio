#include "DSP/MusicalCorrection.h"
#include <iostream>
using namespace liberty::pitch;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){
 MusicalCorrection c;c.prepare(sr);float hz=frequency(60.4f),v=0;for(int i=0;i<100;++i)v=c.update(hz,.99f,0,Scale::Chromatic,440,1,15,0,1,int(sr*.005));if(std::abs(v+40)>.2f||c.note()!=60)return 1;
 for(int i=0;i<100;++i)v=c.update(0,0,0,Scale::Chromatic,440,1,15,0,1,int(sr*.005));if(std::abs(v)>.2f||c.note()!=-1)return 2;
 c.prepare(sr);double natural=0,hard=0;for(int i=0;i<200;++i){float h=frequency(60+.18f*float(std::sin(i*.18)));float z=c.update(h,.99f,0,Scale::Chromatic,440,1,2,1,0,int(sr*.005));if(i>50)natural+=z*z;}c.prepare(sr);for(int i=0;i<200;++i){float h=frequency(60+.18f*float(std::sin(i*.18)));float z=c.update(h,.99f,0,Scale::Chromatic,440,1,2,0,1,int(sr*.005));if(i>50)hard+=z*z;}if(natural>=hard)return 3;
 }return 0;}
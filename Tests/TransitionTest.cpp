#include "DSP/Character.h"
#include "DSP/compressor.h"
#include "DSP/saturation.h"
#include <cmath>
using namespace liberty::dsp;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){Character<compressor::Kernel,6> c;Character<saturation::Kernel,4> s;c.prepare(sr);s.prepare(sr);float cp[]={-20,4,5,80,0,6},sp[]={12,100,0,0};c.configure(cp);s.configure(sp);float prev=0;for(int k=0;k<200;++k){c.setModel(k%6);s.setModel((k+2)%6);c.configure(cp);s.configure(sp);for(int i=0;i<n;++i){float v=.3f*float(std::sin(6.28318530718*200*(k*n+i)/sr));float x[2]{v,v};c.process(x,2);s.process(x,2);if(!std::isfinite(x[0])||std::abs(x[0]-x[1])>1e-6f||std::abs(x[0]-prev)>.5f||!std::isfinite(c.reduction()))return 1;prev=x[0];}}}return 0;}
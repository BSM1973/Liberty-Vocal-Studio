#pragma once
#include "SpaceCommon.h"
namespace liberty::space::doubler {
class Kernel{
 double sr=48000,phase=0;std::array<Line,2> lines;float time=18,separation=8,mod=1.2f,rate=.5f,w=1,mix=.25f;
public:
 void prepare(double sampleRate){sr=sampleRate;phase=0;for(auto& l:lines)l.prepare(sr,.1);}
 void configure(const float* p){time=p[0];separation=p[1];mod=p[2];rate=p[3];w=p[4]*.01f;mix=p[5]*.01f;}
 void process(float* x,int n){if(n<1)return;float l=x[0],r=n==2?x[1]:l;float a=lines[0].read(float(sr*.001*(time+mod*std::sin(phase)))),b=lines[1].read(float(sr*.001*(time+separation+mod*std::sin(phase+pi*.5))));lines[0].push(l);lines[1].push(r);width(a,b,w);x[0]=l+mix*(n==1?(a+b)*.5f:a);if(n==2)x[1]=r+mix*b;phase+=2*pi*rate/sr;if(phase>=2*pi)phase-=2*pi;}
};
}

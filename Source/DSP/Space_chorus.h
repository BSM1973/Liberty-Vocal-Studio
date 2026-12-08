#pragma once
#include "SpaceCommon.h"
namespace liberty::space::chorus {
class Kernel{
 double sr=48000,phase=0;std::array<Line,2> lines;float rate=.8f,depth=3,w=1,fb=.1f,mix=.25f;
public:
 void prepare(double sampleRate){sr=sampleRate;phase=0;for(auto& l:lines)l.prepare(sr,.06);}
 void configure(const float* p){rate=p[0];depth=p[1];w=p[2]*.01f;fb=p[3]*.01f;mix=p[4]*.01f;}
 void process(float* x,int n){if(n<1)return;float l=x[0],r=n==2?x[1]:l;float a=lines[0].read(float(sr*.001*(12+depth*std::sin(phase)))),b=lines[1].read(float(sr*.001*(12+depth*std::sin(phase+pi*.5))));lines[0].push(l+fb*a);lines[1].push(r+fb*b);width(a,b,w);x[0]=l+mix*(n==1?(a+b)*.5f:a);if(n==2)x[1]=r+mix*b;phase+=2*pi*rate/sr;if(phase>=2*pi)phase-=2*pi;}
};
}

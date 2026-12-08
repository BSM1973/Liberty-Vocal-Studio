#pragma once
#include "../DSP/SpaceCommon.h"
namespace liberty::pitch {
// Experimental two-read-head time-domain shifter. Wet delay varies; no fixed
// host latency claim. No allocation or FFT in process().
class GrainShift {
 std::array<space::Line,2> lines;double sr=48000,phase=0;float span=1920,base=240,ratio=1,nominal=1200;
 public:
 void prepare(double rate){sr=rate;span=float(sr*.024);base=float(sr*.003);nominal=base+span*.5f;phase=0;ratio=1;for(auto& l:lines)l.prepare(sr,.06);}
 float referenceDelaySamples()const{return nominal;}
 void setRatio(float r) noexcept{ratio=std::clamp(r,.5f,2.f);}
 void process(float* x,int n) noexcept{
 if(n<1||n>2)return;
 const float a=float(phase),b=a<.5f?a+.5f:a-.5f;
 const float w=.5f-.5f*float(std::cos(2*space::pi*a));
 const float d0=base+span*(ratio>=1?1-a:a),d1=base+span*(ratio>=1?1-b:b);
 for(int c=0;c<n;++c){float dry=x[c];float y=std::abs(ratio-1.f)<1e-6f?lines[c].read(nominal):w*lines[c].read(d0)+(1-w)*lines[c].read(d1);lines[c].push(dry);x[c]=y;}
 phase+=std::abs(double(ratio)-1.)/span;if(phase>=1.)phase-=1.;
 }
};
}
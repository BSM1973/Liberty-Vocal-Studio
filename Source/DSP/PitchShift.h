#pragma once
#include "../DSP/SpaceCommon.h"
namespace liberty::pitch {
// Experimental two-read-head time-domain shifter. Wet delay varies; no fixed
// host latency claim. No allocation or FFT in process().
class GrainShift {
 std::array<space::Line,2> lines;double sr=48000,phase=0;float span=1920,base=240,ratio=1,nominal=1200,targetSpan=1920,spanAlpha=.001f;
 public:
 void prepare(double rate){sr=rate;span=float(sr*.04);base=float(sr*.005);nominal=base+span*.5f;phase=0;ratio=1;targetSpan=span;spanAlpha=float(1-std::exp(-1./(sr*.015)));for(auto& l:lines)l.prepare(sr,.06);}
 void reset() noexcept {span=float(sr*.04);base=float(sr*.005);phase=0;ratio=1;targetSpan=span;for(auto& l:lines)l.reset();}
 float referenceDelaySamples()const{return nominal;}
 void setRatio(float r) noexcept{ratio=std::clamp(r,.5f,2.f);}
 // Match the separation of read heads to a whole number of input periods.
 void setFundamental(float hz) noexcept {
  if(!std::isfinite(hz)||hz<65.f||hz>1000.f)return;
  const float period=float(sr/hz);
  // Bound the integer number of periods BEFORE multiplication.
  // Clipping the resulting span would destroy head phase coherence.
  const float minimum=std::max(1.f,std::ceil(float(sr*.004)/period));
  const float maximum=std::max(minimum,std::floor(float(sr*.023)/period));
  const float count=std::clamp(std::round(float(sr*.020)/period),minimum,maximum);
  targetSpan=2.f*period*count;
 }
 void process(float* x,int n) noexcept{
 if(n<1||n>2)return;
 span+=spanAlpha*(targetSpan-span);base=nominal-span*.5f;
 const float a=float(phase),b=a<.5f?a+.5f:a-.5f;
 const float w=.5f-.5f*float(std::cos(2*space::pi*a));
 const float d0=base+span*a,d1=base+span*b;
 for(int c=0;c<n;++c){float dry=x[c];float y=std::abs(ratio-1.f)<1e-6f?lines[c].read(nominal):w*lines[c].read(d0)+(1-w)*lines[c].read(d1);lines[c].push(dry);x[c]=y;}
 phase+=(1.-double(ratio))/span;if(phase>=1.)phase-=1.;else if(phase<0.)phase+=1.;
 }
};
}
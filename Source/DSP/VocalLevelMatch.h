#pragma once
#include <algorithm>
#include <cmath>
namespace liberty::dsp {
// Optional stereo-linked level matching, before manual output gain. No buffers,
// allocation or added latency. A separate instantaneous sample-peak guard
// protects the output while enabled; this is not a true-peak limiter.
class VocalLevelMatch {
 float inEnergy=0,wetEnergy=0,gain=1,guard=1,energyCoeff=0,gainCoeff=0,releaseCoeff=0;
public:
 static constexpr float ceiling=.70f;
 void prepare(double sr){inEnergy=wetEnergy=0;gain=guard=1;
  energyCoeff=float(1.-std::exp(-1./(.025*sr)));
  gainCoeff=float(1.-std::exp(-1./(.045*sr)));
  releaseCoeff=float(1.-std::exp(-1./(.030*sr)));
 }
 float match(const float* reference,const float* wet,int channels){
  if(channels<=0)return 1;
  float a=0,b=0;for(int c=0;c<channels;++c){a+=reference[c]*reference[c];b+=wet[c]*wet[c];}
  a/=channels;b/=channels;inEnergy+=energyCoeff*(a-inEnergy);wetEnergy+=energyCoeff*(b-wetEnergy);
  // Freeze adaptation during silence and strongly gated material; do not
  // chase reverb tails, ambient noise or amplify a muted signal.
  if(inEnergy>1e-6f&&wetEnergy>1e-8f&&a>1e-8f){
   const float target=std::clamp(1.035f*std::sqrt(inEnergy/std::max(wetEnergy,1e-8f)),.25f,4.f);
   gain+=gainCoeff*(target-gain);
  }
  return gain;
 }
 float protect(const float* samples,int channels){
  float peak=0;for(int c=0;c<channels;++c)peak=std::max(peak,std::abs(samples[c]));
  const float target=std::min(1.f,ceiling/std::max(peak,1e-12f));
  guard=target<guard?target:guard+releaseCoeff*(target-guard);
  return guard;
 }
};
}

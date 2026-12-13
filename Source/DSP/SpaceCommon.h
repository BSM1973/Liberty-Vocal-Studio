#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <cstddef>
namespace liberty::space {
inline constexpr double pi=3.14159265358979323846;
inline float pole(double sr,float ms){return float(std::exp(-1000.0/(sr*std::max(.1f,ms))));}
class Line {
 std::vector<float> memory;size_t head=0;
public:
 void prepare(double sr,double seconds){memory.assign(size_t(std::ceil(sr*seconds))+4,0.f);head=0;}
 void reset() noexcept {std::fill(memory.begin(),memory.end(),0.f);head=0;}
 float read(float samples) const noexcept {
  if(memory.empty())return 0.f;
  float d=std::clamp(samples,1.f,float(memory.size()-2));size_t whole=size_t(d);float frac=d-float(whole);
  size_t a=(head+memory.size()-whole)%memory.size(),b=(a+memory.size()-1)%memory.size();
  return memory[a]+frac*(memory[b]-memory[a]);
 }
 void push(float x) noexcept {if(!memory.empty()){memory[head]=x;if(++head==memory.size())head=0;}}
};
class Ducker {
 double sr=48000.;float gain=1.f,threshold=.03162278f,range=18.f,attack=0.f,release=0.f,holdMs=25.f;int hold=0,holdSamples=0;
public:
 void prepare(double rate){sr=rate;gain=1;hold=0;configure(-30,18,5,180,25);}
 void configure(float thresholdDb,float rangeDb,float attackMs,float releaseMs,float holdTimeMs) noexcept {
  threshold=std::pow(10.f,std::clamp(thresholdDb,-60.f,-6.f)*.05f);range=std::clamp(rangeDb,0.f,36.f);
  attack=pole(sr,std::clamp(attackMs,.1f,100.f));release=pole(sr,std::clamp(releaseMs,20.f,1500.f));holdMs=std::clamp(holdTimeMs,0.f,250.f);holdSamples=int(sr*.001*holdMs);hold=std::min(hold,holdSamples);
 }
 float process(float level,float amount) noexcept {
  amount=std::clamp(amount,0.f,1.f);
  const float over=20.f*std::log10(std::max(level,threshold)/threshold);
  const float reduction=amount*std::clamp(over,0.f,range);
  float target=std::pow(10.f,-reduction*.05f);
  if(target<gain){hold=holdSamples;gain=target+attack*(gain-target);}
  else if(amount>0.f&&hold>0){--hold;}
  else {hold=0;gain=target+release*(gain-target);}
  return gain;
 }
 float reductionDb() const noexcept {return -20.f*std::log10(std::max(gain,1e-6f));}
};
inline void width(float& l,float& r,float factor) noexcept {float m=(l+r)*.5f,s=(l-r)*.5f*factor;l=m+s;r=m-s;}
}

#pragma once
#include "PitchDetector.h"
namespace liberty::pitch {
class RollingDetector {
 static constexpr int ringSize=1024,window=384,capacity=256;
 std::array<float,ringSize> ring{};std::array<double,capacity> corr{},delayedEnergy{};
 int head=0,count=0,phase=0,factor=4,lo=12,hi=184,hop=60,tick=0;
 double rate=12000,energy=0;float low1=0,low2=0,dc=0,lowCoeff=.1f,dcCoeff=.02f;
 Estimate estimate{};
 float back(int d)const noexcept{return ring[(head-d+ringSize)&(ringSize-1)];}
 void evaluate() noexcept {
  estimate={};if(energy/window<1e-7)return;
  std::array<float,capacity> score{};
  for(int lag=lo;lag<=hi;++lag)score[lag]=float(corr[lag]/std::sqrt(std::max(1e-20,energy*delayedEnergy[lag])));
  for(int lag=lo+1;lag<hi;++lag)if(score[lag]>.82f&&score[lag]>=score[lag-1]&&score[lag]>score[lag+1]){
   float a=score[lag-1],b=score[lag],c=score[lag+1],den=a-2*b+c;float off=std::abs(den)>1e-6f?std::clamp(.5f*(a-c)/den,-.5f,.5f):0.f;estimate={float(rate/(lag+off)),std::clamp(b,0.f,1.f)};break;
  }
 }
public:
 void prepare(double sr){ring={};corr={};delayedEnergy={};head=count=phase=tick=0;factor=std::max(1,int(std::round(sr/12000)));rate=sr/factor;lo=std::max(2,int(rate/1000));hi=std::min(capacity-2,int(rate/65));hop=std::max(1,int(rate*.005));low1=low2=dc=0;lowCoeff=float(1-std::exp(-6.28318530718*2500/sr));dcCoeff=float(1-std::exp(-6.28318530718*40/rate));energy=0;estimate={};}
 bool push(float x) noexcept{
  low1+=lowCoeff*(x-low1);low2+=lowCoeff*(low1-low2);if(++phase<factor)return false;phase=0;dc+=dcCoeff*(low2-dc);const float v=low2-dc,old=back(window);
  energy+=double(v)*v-double(old)*old;
  for(int lag=lo;lag<=hi;++lag){const float d=back(lag),o=back(window+lag);corr[lag]+=double(v)*d-double(old)*o;delayedEnergy[lag]+=double(d)*d-double(o)*o;}
  ring[head]=v;head=(head+1)&(ringSize-1);if(count<window+hi)++count;if(++tick<hop)return false;tick=0;if(count<window+hi)return false;evaluate();return true;
 }
 Estimate result()const noexcept{return estimate;}
};
}
#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <atomic>
#include <cstddef>
namespace liberty::pitch {
struct Estimate {float hz=0,confidence=0;};
inline Estimate detect(const float* x,int n,double sr) noexcept {
 if(n<256||sr<6000||sr>16000)return {};
 const int minLag=std::max(2,int(sr/1000)),maxLag=std::min(n/3,int(sr/65));
 std::array<float,256> score{};if(maxLag>=int(score.size()))return {};
 double mean=0,energy=0;for(int i=0;i<n;++i)mean+=x[i];mean/=n;
 for(int i=0;i<n;++i){double v=x[i]-mean;energy+=v*v;}if(energy/n<1e-7)return {};
 const int count=n-maxLag;
 for(int lag=minLag;lag<=maxLag;++lag){double a=0,b=0,c=0;for(int i=0;i<count;++i){double u=x[i]-mean,v=x[i+lag]-mean;a+=u*u;b+=v*v;c+=u*v;}score[lag]=float(c/std::sqrt(std::max(1e-20,a*b)));}
 int best=0;for(int lag=minLag+1;lag<maxLag;++lag)if(score[lag]>.82f&&score[lag]>=score[lag-1]&&score[lag]>score[lag+1]){best=lag;break;}
 if(!best)return {};
 float a=score[best-1],b=score[best],c=score[best+1],den=a-2*b+c;float offset=std::abs(den)>1e-6f?std::clamp(.5f*(a-c)/den,-.5f,.5f):0;
 return {float(sr/(best+offset)),std::clamp(b,0.f,1.f)};
}
class Mailbox {
 std::array<float,768> frame{};std::atomic<bool> ready{false};int index=0,phase=0,factor=4;float low=0,coeff=.1f;
 double captureRate=12000;std::atomic<double> publishedRate{12000};
public:
 void prepare(double sr){factor=std::max(1,int(std::round(sr/12000)));captureRate=sr/factor;coeff=float(1-std::exp(-6.28318530718*2500/sr));phase=0;low=0;index=0;}
 void push(float sample) noexcept {low+=coeff*(sample-low);if(++phase<factor)return;phase=0;if(ready.load(std::memory_order_acquire))return;frame[index++]=low;if(index==int(frame.size())){index=0;publishedRate.store(captureRate,std::memory_order_relaxed);ready.store(true,std::memory_order_release);}}
 bool read(std::array<float,768>& dst,double& sr) noexcept {if(!ready.load(std::memory_order_acquire))return false;dst=frame;sr=publishedRate.load(std::memory_order_relaxed);ready.store(false,std::memory_order_release);return true;}
};
}
#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::pitch {
template<int Order=12> class Envelope {
 std::array<double,Order+1> a{};std::array<double,Order> input{},output{};
public:
 Envelope(){a[0]=1;}
 bool fit(const float* x,int n) noexcept {
  if(n<=Order*2)return false;std::array<double,Order+1> r{},next{};
  for(int lag=0;lag<=Order;++lag)for(int i=lag;i<n;++i)r[lag]+=double(x[i])*x[i-lag];
  if(r[0]<1e-8)return false;r[0]*=1.0001;std::array<double,Order+1> candidate{};candidate[0]=1;double error=r[0];
  for(int i=1;i<=Order;++i){double acc=r[i];for(int j=1;j<i;++j)acc+=candidate[j]*r[i-j];double k=std::clamp(-acc/std::max(error,1e-12),-.96,.96);next=candidate;next[i]=k;for(int j=1;j<i;++j)next[j]=candidate[j]+k*candidate[i-j];candidate=next;error*=1-k*k;}
  a=candidate;return true;
 }
 void reset() noexcept {input={};output={};}
 float residual(float x) noexcept{double y=x;for(int j=1;j<=Order;++j)y+=a[j]*input[j-1];for(int j=Order-1;j>0;--j)input[j]=input[j-1];input[0]=x;return float(y);}
 float resynth(float e) noexcept{double y=e;for(int j=1;j<=Order;++j)y-=a[j]*output[j-1];for(int j=Order-1;j>0;--j)output[j]=output[j-1];output[0]=y;return float(y);}
 const auto& coefficients()const noexcept{return a;}
};
}
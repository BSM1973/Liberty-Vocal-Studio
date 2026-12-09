#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::pitch {
// Experimental causal LPC tracking, no heap allocation. Reflection coefficients
// interpolated before polynomial reconstruction, not direct pole interpolation.
class AdaptiveEnvelope {
 static constexpr int order=12,win=512;
 std::array<float,win> history{};
 std::array<double,order+1> target{},current{},a{};
 std::array<double,order> input{},output{};
 int head=0,count=0,phase=0,factor=4,hop=64,tick=0;
 std::array<double,win> window{};double alpha=.1;float lp=0,lpCoeff=.2f;bool valid=false;
 void fit(){
  std::array<double,order+1> r{},poly{},next{},candidate{};poly[0]=1;
  std::array<double,win> tapered{};
  for(int i=0;i<win;++i)tapered[i]=double(history[(head+i)%win])*window[i];
  for(int lag=0;lag<=order;++lag)for(int i=lag;i<win;++i)r[lag]+=tapered[i]*tapered[i-lag];
  if(r[0]<1e-6)return;r[0]*=1.001;double error=r[0];
  for(int i=1;i<=order;++i){double acc=r[i];for(int j=1;j<i;++j)acc+=poly[j]*r[i-j];double k=std::clamp(-acc/std::max(error,1e-12),-.92,.92);candidate[i]=k;next=poly;next[i]=k;for(int j=1;j<i;++j)next[j]=poly[j]+k*poly[i-j];poly=next;error*=1-k*k;}
  target=candidate;valid=true;
 }
 void rebuild(){std::array<double,order+1> p{},q{};p[0]=1;for(int i=1;i<=order;++i){current[i]+=alpha*(target[i]-current[i]);q=p;q[i]=current[i];for(int j=1;j<i;++j)q[j]=p[j]+current[i]*p[i-j];p=q;}a=p;double contraction=1.;for(int i=1;i<=order;++i){contraction*=0.9;a[i]*=contraction;}}
public:
 void prepare(double sr){for(int i=0;i<win;++i)window[i]=.5-.5*std::cos(6.28318530718*i/(win-1));history={};target={};current={};a={};a[0]=1;input={};output={};head=count=phase=tick=0;factor=std::max(1,int(std::round(sr/12000)));double rate=sr/factor;hop=std::max(1,int(rate*.008));alpha=1-std::exp(-hop/(rate*.035));lp=0;lpCoeff=float(1-std::exp(-6.28318530718*2500/sr));valid=false;}
 bool push(float x){lp+=lpCoeff*(x-lp);if(++phase<factor)return false;phase=0;history[head]=lp;head=(head+1)%win;count=std::min(win,count+1);if(++tick<hop)return false;tick=0;if(count<win)return false;fit();rebuild();return valid;}
 int spacing()const{return factor;}
 bool ready()const{return valid;}
 const auto& reflection()const{return current;}
 const auto& coefficients()const{return a;}
};
}
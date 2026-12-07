#pragma once
#include <algorithm>
#include <array>
namespace liberty::dsp {
template<class Kernel,size_t N> class Character {
 Kernel a,b; std::array<float,N> params{};int current=0,target=0,requested=0,left=0,total=1;bool configured=false;
public:
 void prepare(double sr){a.prepare(sr);b.prepare(sr);total=std::max(1,int(sr*.020));left=0;configured=false;current=target=requested=0;}
 void setModel(int m){requested=std::clamp(m,0,5);}
 void configure(const float* p){std::copy_n(p,N,params.begin());if(!configured){current=target=requested;a.setModel(current);b=a;configured=true;}a.configure(p);if(left)b.configure(p);}
 void process(float* x,int n){if(!left&&requested!=current){b=a;target=requested;b.setModel(target);b.configure(params.data());left=total;}
  if(!left){a.process(x,n);return;}
  float y[2]{x[0],x[1]};a.process(x,n);b.process(y,n);float w=1.f-float(left)/float(total);for(int c=0;c<n;++c)x[c]+=w*(y[c]-x[c]);if(--left==0){a=b;current=target;}}
 float reduction() const {if constexpr(requires(const Kernel& k){k.reduction();}){return left?a.reduction()+(1.f-float(left)/total)*(b.reduction()-a.reduction()):a.reduction();}else return 0.f;}
};
}

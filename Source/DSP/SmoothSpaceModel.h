#pragma once
#include <algorithm>
namespace liberty::space {
// Fade wet output only; keep the dry path and delay line state intact.
template<class Kernel> class SmoothModel {
 Kernel kernel; int current=0,requested=0;float wet=1,step=1;bool initial=true;
public:
 void prepare(double sr){kernel.prepare(sr);wet=1;step=1.f/float(std::max(1.,sr*.015));initial=true;}
 void configure(const float* p){kernel.configure(p);}
 void setModel(int m){requested=m;if(initial){current=m;kernel.setModel(m);initial=false;}}
 void process(float* x,int n,float detector=-1.f){
  if(current!=requested){wet=std::max(0.f,wet-step);if(wet<=0.f){current=requested;kernel.setModel(current);}}
  else wet=std::min(1.f,wet+step);
  float dry[2]{x[0],x[1]};kernel.process(x,n,detector);for(int c=0;c<n;++c)x[c]=dry[c]+wet*(x[c]-dry[c]);
 }
 float duckReductionDb() const{return kernel.duckReductionDb();}
};
}
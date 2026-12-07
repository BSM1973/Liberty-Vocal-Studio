#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::dsp::eq {
inline float amp(float db){return std::pow(10.f,db*.05f);}
inline float db(float x){return 20.f*std::log10(std::max(x,1e-10f));}
inline float pole(double sr,float ms){return float(std::exp(-1.0/(sr*std::max(.0001,double(ms)*.001))));}
inline float follow(float previous,float target,float attack,float release){const float c=target>previous?attack:release;return target+c*(previous-target);}
inline float peak(const float* x,int n){float m=0;for(int i=0;i<n;++i)m=std::max(m,std::abs(x[i]));return m;}
struct Biquad {
 float b0=1,b1=0,b2=0,a1=0,a2=0;std::array<float,2> z1{},z2{};
 void set(double sr,float f,float q,float gain,int type){
  const double w=6.283185307179586*std::clamp(double(f),10.0,sr*.45)/sr, c=std::cos(w),s=std::sin(w),a=s/(2*q),A=std::pow(10.,gain/40.);double n0=1,n1=0,n2=0,d0=1,d1=0,d2=0;
  if(type==0||type==1){n0=type==0?(1+c)/2:(1-c)/2;n1=type==0?-(1+c):1-c;n2=n0;d0=1+a;d1=-2*c;d2=1-a;}
  else if(type==2){n0=1+a*A;n1=-2*c;n2=1-a*A;d0=1+a/A;d1=-2*c;d2=1-a/A;}
  else {double t=2*std::sqrt(A)*s/std::sqrt(2.0);if(type==3){n0=A*((A+1)-(A-1)*c+t);n1=2*A*((A-1)-(A+1)*c);n2=A*((A+1)-(A-1)*c-t);d0=(A+1)+(A-1)*c+t;d1=-2*((A-1)+(A+1)*c);d2=(A+1)+(A-1)*c-t;}else{n0=A*((A+1)+(A-1)*c+t);n1=-2*A*((A-1)+(A+1)*c);n2=A*((A+1)+(A-1)*c-t);d0=(A+1)-(A-1)*c+t;d1=2*((A-1)-(A+1)*c);d2=(A+1)-(A-1)*c-t;}}
  b0=float(n0/d0);b1=float(n1/d0);b2=float(n2/d0);a1=float(d1/d0);a2=float(d2/d0);
 }
 float run(float x,int c){float y=b0*x+z1[c];z1[c]=b1*x-a1*y+z2[c];z2[c]=b2*x-a2*y;return y;}
};
class Kernel{
 double sr=48000;std::array<Biquad,8> bands{};std::array<float,8> last{};bool configured=false;
 public:
 void prepare(double rate){sr=rate;bands={};configured=false;}
 void configure(const float* p){if(configured&&std::equal(last.begin(),last.end(),p))return;std::copy_n(p,8,last.begin());configured=true;
 bands[0].set(sr,p[0],.707f,0,0);bands[1].set(sr,160,.707f,p[1],3);bands[2].set(sr,340,1,p[2],2);bands[3].set(sr,950,1,p[3],2);bands[4].set(sr,3000,1,p[4],2);bands[5].set(sr,7600,.707f,p[5],4);bands[6].set(sr,11500,.707f,p[6],4);bands[7].set(sr,p[7],.707f,0,1);}
 void process(float* x,int n){for(int c=0;c<n;++c)for(auto& b:bands)x[c]=b.run(x[c],c);}
};
}

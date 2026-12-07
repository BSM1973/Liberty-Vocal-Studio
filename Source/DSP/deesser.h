#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::dsp::deesser {
inline float amp(float db){return std::pow(10.f,db*.05f);}
inline float db(float x){return 20.f*std::log10(std::max(x,1e-10f));}
inline float pole(double sr,float ms){return float(std::exp(-1.0/(sr*std::max(.0001,double(ms)*.001))));}
inline float follow(float previous,float target,float attack,float release){const float c=target>previous?attack:release;return target+c*(previous-target);}
inline float peak(const float* x,int n){float m=0;for(int i=0;i<n;++i)m=std::max(m,std::abs(x[i]));return m;}
class Kernel{
 double sr=48000;std::array<float,2> lp{};float coeff=0,env=0,gain=1,threshold=-26,reduction=9,a=0,r=0;
 public:
 void prepare(double rate){sr=rate;lp={};env=0;gain=1;}
 void configure(const float* p){coeff=float(std::exp(-6.283185307179586*std::min(double(p[0]),sr*.45)/sr));threshold=p[1];reduction=p[2];a=pole(sr,1);r=pole(sr,p[3]);}
 void process(float* x,int n){float hi[2]{},peakHi=0;for(int c=0;c<n;++c){lp[c]=(1-coeff)*x[c]+coeff*lp[c];hi[c]=x[c]-lp[c];peakHi=std::max(peakHi,std::abs(hi[c]));}env=follow(env,peakHi,a,r);float target=amp(-std::clamp((db(env)-threshold)*.8f,0.f,reduction));gain=follow(gain,target,r,a);for(int c=0;c<n;++c)x[c]=lp[c]+gain*hi[c];}
};
}

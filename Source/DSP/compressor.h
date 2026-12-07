#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::dsp::compressor {
inline float amp(float db){return std::pow(10.f,db*.05f);}
inline float db(float x){return 20.f*std::log10(std::max(x,1e-10f));}
inline float pole(double sr,float ms){return float(std::exp(-1.0/(sr*std::max(.0001,double(ms)*.001))));}
inline float follow(float previous,float target,float attack,float release){const float c=target>previous?attack:release;return target+c*(previous-target);}
inline float peak(const float* x,int n){float m=0;for(int i=0;i<n;++i)m=std::max(m,std::abs(x[i]));return m;}
class Kernel{
 double sr=48000;float env=0,gain=1,t=-20,r=4,a=0,b=0,m=1,k=6;
 public:
 void prepare(double rate){sr=rate;env=0;gain=1;}
 void configure(const float* p){t=p[0];r=p[1];a=pole(sr,p[2]);b=pole(sr,p[3]);m=amp(p[4]);k=p[5];}
 void process(float* x,int n){env=follow(env,peak(x,n),a,b);const float over=db(env)-t;float reduction=std::max(0.f,over);if(k>0&&over>-k*.5f&&over<k*.5f)reduction=(over+k*.5f)*(over+k*.5f)/(2*k);float target=amp(-reduction*(1-1/r));gain=follow(gain,target,b,a);for(int c=0;c<n;++c)x[c]*=gain*m;}
};
}

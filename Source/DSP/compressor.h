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
 double sr=48000;float env=0,gain=1,t=-20,r=4,a=0,b=0,m=1,k=6;int model=0;
 public:
 float reduction() const {return std::max(0.f,-db(gain));}
 void setModel(int v){model=std::clamp(v,0,5);}
 void prepare(double rate){sr=rate;env=0;gain=1;}
 void configure(const float* p){t=p[0];r=p[1];const float attacks[]={1.f,2.4f,.35f,.7f,1.5f,.5f},releases[]={1.f,2.f,.65f,.85f,1.4f,.75f};a=pole(sr,p[2]*attacks[model]);b=pole(sr,p[3]*releases[model]);m=amp(p[4]);k=std::clamp(p[5]+(model==1?4.f:model==2?-3.f:model==4?3.f:0.f),0.f,18.f);}
 void process(float* x,int n){env=follow(env,peak(x,n),a,b);const float over=db(env)-t;float reduction=std::max(0.f,over);if(k>0&&over>-k*.5f&&over<k*.5f)reduction=(over+k*.5f)*(over+k*.5f)/(2*k);const float shapes[]={1.f,.88f,1.12f,1.04f,.94f,1.05f};float target=amp(-reduction*shapes[model]*(1-1/r));gain=follow(gain,target,b,a);for(int c=0;c<n;++c)x[c]*=gain*m;}
};
}

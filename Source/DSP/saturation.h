#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::dsp::saturation {
inline float amp(float db){return std::pow(10.f,db*.05f);}
inline float db(float x){return 20.f*std::log10(std::max(x,1e-10f));}
inline float pole(double sr,float ms){return float(std::exp(-1.0/(sr*std::max(.0001,double(ms)*.001))));}
inline float follow(float previous,float target,float attack,float release){const float c=target>previous?attack:release;return target+c*(previous-target);}
inline float peak(const float* x,int n){float m=0;for(int i=0;i<n;++i)m=std::max(m,std::abs(x[i]));return m;}
class Kernel{
 double sr=48000;std::array<float,2> lp{};float drive=1,mix=1,tone=0,trim=1,co=0;int model=0;
 public:
 void setModel(int v){model=std::clamp(v,0,5);}
 void prepare(double rate){sr=rate;lp={};co=float(std::exp(-6.283185307179586*3000/sr));}
 void configure(const float* p){drive=amp(p[0]);mix=p[1]*.01f;tone=p[2]*.005f;trim=amp(p[3]);}
 void process(float* x,int n){for(int c=0;c<n;++c){const float z=x[c]*drive;float shaped=0;switch(model){case 0:shaped=std::tanh(z);break;case 1:shaped=z/(1.f+std::abs(z));break;case 2:shaped=std::atan(z)*.63661977f;break;case 3:shaped=std::tanh(z+.12f*z*z)-.05f*std::tanh(z*z);break;case 4:shaped=std::tanh(z*.7f)*.7f+std::tanh(z*1.7f)*.3f;break;default:shaped=std::clamp(z,-1.f,1.f);break;}float wet=shaped/std::max(1.f,drive*.65f);lp[c]=(1-co)*wet+co*lp[c];wet+=tone*(wet-lp[c]);x[c]=((1-mix)*x[c]+mix*wet)*trim;}}
};
}

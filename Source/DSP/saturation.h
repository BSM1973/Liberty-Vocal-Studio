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
 double sr=48000;std::array<float,2> lp{};float drive=1,mix=1,tone=0,trim=1,co=0;
 public:
 void prepare(double rate){sr=rate;lp={};co=float(std::exp(-6.283185307179586*3000/sr));}
 void configure(const float* p){drive=amp(p[0]);mix=p[1]*.01f;tone=p[2]*.005f;trim=amp(p[3]);}
 void process(float* x,int n){for(int c=0;c<n;++c){float wet=std::tanh(x[c]*drive)/std::max(1.f,drive*.65f);lp[c]=(1-co)*wet+co*lp[c];wet+=tone*(wet-lp[c]);x[c]=((1-mix)*x[c]+mix*wet)*trim;}}
};
}

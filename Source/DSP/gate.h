#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::dsp::gate {
inline float amp(float db){return std::pow(10.f,db*.05f);}
inline float db(float x){return 20.f*std::log10(std::max(x,1e-10f));}
inline float pole(double sr,float ms){return float(std::exp(-1.0/(sr*std::max(.0001,double(ms)*.001))));}
inline float follow(float previous,float target,float attack,float release){const float c=target>previous?attack:release;return target+c*(previous-target);}
inline float peak(const float* x,int n){float m=0;for(int i=0;i<n;++i)m=std::max(m,std::abs(x[i]));return m;}
class Kernel {
 double sr=48000;float envelope=0,gain=1,threshold=-45,range=24,ratio=3,attack=0,release=0;
 public:
 void prepare(double rate){sr=rate;envelope=0;gain=1;}
 void configure(const float* p){threshold=p[0];range=p[1];ratio=p[2];attack=pole(sr,p[3]);release=pole(sr,p[4]);}
 void process(float* x,int n){envelope=follow(envelope,peak(x,n),attack,release);float target=amp(std::max(-range,std::min(0.f,(db(envelope)-threshold)*(ratio-1))));gain=follow(gain,target,attack,release);for(int c=0;c<n;++c)x[c]*=gain;}
};
}

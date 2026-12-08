#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace liberty::pitch {
enum class Scale {Chromatic,Major,Minor,HarmonicMinor,MelodicMinor,MajorPentatonic,MinorPentatonic,Dorian,Phrygian,Mixolydian,Blues};
inline constexpr std::array<unsigned,11> masks={0xfff,0xab5,0x5ad,0x9ad,0xaad,0x295,0x4a9,0x6ad,0x5ab,0x6b5,0x4e9};
inline int pitchClass(int n){return (n%12+12)%12;}
inline bool allowed(int note,int root,Scale scale){return (masks[std::clamp(int(scale),0,10)]&(1u<<pitchClass(note-root)))!=0;}
inline float midi(float hz,float tuning=440){return 69.f+12.f*std::log2(std::max(hz,1e-6f)/tuning);}
inline float frequency(float note,float tuning=440){return tuning*std::exp2((note-69)/12);}
inline int nearest(float note,int root,Scale scale){int center=int(std::floor(note)),best=center;float dist=100;for(int n=center-12;n<=center+12;++n)if(allowed(n,root,scale)){float d=std::abs(note-n);if(d<dist){dist=d;best=n;}}return best;}
class Retune {
 double sr=48000;float cents=0;
 public:
 void prepare(double rate){sr=rate;cents=0;}
 float update(float observed,int root,Scale scale,float amount,float speedMs,int samples){float target=(nearest(observed,root,scale)-observed)*100.f*std::clamp(amount,0.f,1.f);float a=float(std::exp(-std::max(0,samples)/(sr*.001*std::max(.1f,speedMs))));cents=target+a*(cents-target);return cents;}
};
}
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <cstddef>
namespace liberty::space {
inline constexpr double pi=3.14159265358979323846;
inline float pole(double sr,float ms){return float(std::exp(-1000.0/(sr*std::max(.1f,ms))));}
class Line {
 std::vector<float> memory;size_t head=0;
public:
 void prepare(double sr,double seconds){memory.assign(size_t(std::ceil(sr*seconds))+4,0.f);head=0;}
 float read(float samples) const noexcept {
  if(memory.empty())return 0.f;
  float d=std::clamp(samples,1.f,float(memory.size()-2));size_t whole=size_t(d);float frac=d-float(whole);
  size_t a=(head+memory.size()-whole)%memory.size(),b=(a+memory.size()-1)%memory.size();
  return memory[a]+frac*(memory[b]-memory[a]);
 }
 void push(float x) noexcept {if(!memory.empty()){memory[head]=x;if(++head==memory.size())head=0;}}
};
class Ducker {
 float env=0,attack=0,release=0;
public:
 void prepare(double sr){env=0;attack=pole(sr,5);release=pole(sr,180);}
 float process(float level,float amount) noexcept {float c=level>env?attack:release;env=level+c*(env-level);return 1.f/(1.f+std::clamp(amount,0.f,1.f)*12.f*env);}
};
inline void width(float& l,float& r,float factor) noexcept {float m=(l+r)*.5f,s=(l-r)*.5f*factor;l=m+s;r=m-s;}
}

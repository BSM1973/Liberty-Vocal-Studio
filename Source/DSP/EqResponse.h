#pragma once
#include "eq.h"
#include "MacroMap.h"
#include <complex>
namespace liberty::dsp {
class EqTargetResponse {
 std::array<eq::Biquad,8> b{};double sr=48000.;bool enabled=false;
public:
 EqTargetResponse(const std::array<float,8>& p,double rate,bool active):sr(rate),enabled(active){
 b[0].set(sr,p[0],.707f,0,0);b[1].set(sr,160,.707f,p[1],3);b[2].set(sr,340,1,p[2],2);b[3].set(sr,950,1,p[3],2);b[4].set(sr,3000,1,p[4],2);b[5].set(sr,7600,.707f,p[5],4);b[6].set(sr,11500,.707f,p[6],4);b[7].set(sr,p[7],.707f,0,1);
 }
 float at(float hz) const {
 if(!enabled)return 0.f;
 auto z=std::polar(1.0,-6.283185307179586*std::clamp(double(hz),1.0,sr*.499)/sr);double db=0;for(auto& f:b){auto h=(double(f.b0)+double(f.b1)*z+double(f.b2)*z*z)/(1.+double(f.a1)*z+double(f.a2)*z*z);db+=20*std::log10(std::max(1e-10,std::abs(h)));}return float(db);
 }
};
inline float eqTargetDb(const std::array<float,8>& p,double sr,float hz,bool enabled){return EqTargetResponse(p,sr,enabled).at(hz);}
}
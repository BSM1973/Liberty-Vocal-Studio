#pragma once
#include "PitchScale.h"
namespace liberty::pitch {
class MusicalCorrection {
 double sr=48000;float cents=0,center=0;int target=0;bool voiced=false;
public:
 void prepare(double rate){sr=rate;cents=0;center=0;target=0;voiced=false;}
 float update(float hz,float confidence,int root,Scale scale,float tuning,float amount,float speed,float humanize,int mode,int samples) noexcept {
  float desired=0;
  if(hz>0&&confidence>=.82f){
   const float observed=midi(hz,tuning);
   if(!voiced){center=observed;target=nearest(observed,root,scale);voiced=true;}
   const float smooth=float(std::exp(-samples/(sr*.09)));center=observed+smooth*(center-observed);
   const float note=mode==1?observed:center;
   const int candidate=nearest(note,root,scale);
   if(!allowed(target,root,scale)||std::abs(note-candidate)+.12f<std::abs(note-target))target=candidate;
   const float keep=mode==1?0.f:std::clamp(humanize,0.f,1.f);
   desired=(target-observed+keep*(observed-center))*100.f*std::clamp(amount,0.f,1.f);
   desired=std::clamp(desired,-400.f,400.f);
  }else voiced=false;
  const float a=float(std::exp(-samples/(sr*.001*std::max(.1f,speed))));cents=desired+a*(cents-desired);return cents;
 }
 int note()const noexcept{return voiced?target:-1;}
};
}
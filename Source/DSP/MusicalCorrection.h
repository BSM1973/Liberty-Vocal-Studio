#pragma once
#include "PitchScale.h"
namespace liberty::pitch {
class MusicalCorrection {
 double sr=48000;float cents=0,center=0;int target=0;bool voiced=false;bool wasForced=false;
public:
 void prepare(double rate){sr=rate;cents=0;center=0;target=0;voiced=false;wasForced=false;}
 float update(float hz,float confidence,int root,Scale scale,float tuning,float amount,float speed,float humanize,int mode,int samples,int forced=-1) noexcept {
  float desired=0;
  if(hz>0&&confidence>=.82f){
   const float observed=midi(hz,tuning);
   if(!voiced){center=observed;target=nearest(observed,root,scale);voiced=true;}
   const float smooth=float(std::exp(-samples/(sr*.09)));center=observed+smooth*(center-observed);
   const float note=mode==1?observed:center;
   const int candidate=forced>=0?forced:nearest(note,root,scale);
   if(forced>=0||wasForced||!allowed(target,root,scale)||std::abs(note-candidate)+.12f<std::abs(note-target))target=candidate;
   const float keep=mode==1||forced>=0?0.f:std::clamp(humanize,0.f,1.f);
   desired=(target-observed+keep*(observed-center))*100.f*std::clamp(amount,0.f,1.f);
   // MIDI-directed transposition supports the shifter's full octave range.
   const float limit=forced>=0?1200.f:400.f;desired=std::clamp(desired,-limit,limit);
  }else voiced=false;wasForced=forced>=0;
  const float a=float(std::exp(-samples/(sr*.001*std::max(.1f,speed))));cents=desired+a*(cents-desired);return cents;
 }
 int note()const noexcept{return voiced?target:-1;}
};
}
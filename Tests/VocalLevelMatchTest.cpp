#include "DSP/VocalLevelMatch.h"
#include <iostream>
#include <cmath>
using liberty::dsp::VocalLevelMatch;
int main(){
 for(double sr:{44100.,48000.,96000.,192000.}){
  VocalLevelMatch m;m.prepare(sr);float in[2]{.1f,.05f},wet[2]{.025f,.0125f};float g=1;
  for(int i=0;i<int(sr*.5);++i)g=m.match(in,wet,2);
  if(g<3.8f||g>4.01f)return 1;
  float silence[2]{};for(int i=0;i<int(sr*.5);++i)if(std::abs(m.match(silence,wet,2)-g)>1e-6f)return 2;
  float peak[2]{1.4f,-.7f};float protection=m.protect(peak,2);if(std::abs(protection-.5f)>1e-5f)return 3;
  float quiet[2]{.1f,-.1f};for(int i=0;i<int(sr*.4);++i)protection=m.protect(quiet,2);
  if(protection<.999f||protection>1.f)return 4;
  m.prepare(sr);for(int i=0;i<int(sr*.5);++i)g=m.match(in,in,2);
  if(g<1.02f||g>1.05f)return 5;
 }
 std::cout<<"Stereo-linked level match, silence hold and sample peak protection passed.\n";return 0;
}

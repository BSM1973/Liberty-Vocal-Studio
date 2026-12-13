#pragma once
#include "../DSP/SpaceCommon.h"
namespace liberty::pitch {
class VoicedBlend {
 std::array<space::Line,2> lines;float mix=0,step=1,delay=1200;
public:
 void prepare(double sr,float delaySamples){for(auto& l:lines)l.prepare(sr,.06);delay=delaySamples;mix=0;step=1.f/float(std::max(1.,sr*.008));}
 void reset() noexcept {for(auto& l:lines)l.reset();mix=0;}
 void process(const float* input,float* shifted,int n,bool voiced){mix=std::clamp(mix+(voiced?step:-step),0.f,1.f);for(int c=0;c<n;++c){float dry=lines[c].read(delay);lines[c].push(input[c]);shifted[c]=dry+mix*(shifted[c]-dry);}}
};
}
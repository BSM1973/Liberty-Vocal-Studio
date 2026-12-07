#pragma once
#include <algorithm>
namespace liberty::dsp {
inline float mapped(float base,float macro,float depth,float lo,float hi){return std::clamp(base+(macro-.5f)*2.f*depth,lo,hi);}
}
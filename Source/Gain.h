#pragma once
#include <cmath>
namespace liberty {
inline float dbToGain(float db) noexcept { return std::pow(10.0f, db / 20.0f); }
inline float applyGain(float x, float gain) noexcept { return x * gain; }
}

#pragma once
#include <array>
#include <atomic>
namespace liberty::dsp {
class Spectrum {
public:
 static constexpr int size=2048;
 void push(float sample) noexcept {
  if(ready.load(std::memory_order_acquire))return;
  data[(size_t)index++]=sample;
  if(index==size){index=0;ready.store(true,std::memory_order_release);}
 }
 bool read(std::array<float,size>& out) noexcept {
  if(!ready.load(std::memory_order_acquire))return false;
  out=data;ready.store(false,std::memory_order_release);return true;
 }
private:
 std::array<float,size> data{};int index=0;std::atomic<bool> ready{false};
};
}
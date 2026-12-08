#pragma once
#include <array>
#include <cstdint>
namespace liberty::pitch {
class MidiTargets {
 std::array<std::array<std::uint64_t,128>,16> held{};std::uint64_t order=0;
public:
 void reset(){held={};order=0;}
 void on(int channel,int note){if(channel>=1&&channel<=16&&note>=0&&note<128)held[channel-1][note]=++order;}
 void off(int channel,int note){if(channel>=1&&channel<=16&&note>=0&&note<128)held[channel-1][note]=0;}
 void clear(int channel){if(channel>=1&&channel<=16)held[channel-1]={};}
 int note()const{std::uint64_t last=0;int result=-1;for(auto& channel:held)for(int n=0;n<128;++n)if(channel[n]>last){last=channel[n];result=n;}return result;}
};
}
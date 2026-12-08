#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <chrono>
#include <cmath>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());
auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
if(!set("pitch_studio",1)||!set("pitch_formants_qa",1)||!set("pitch_amount",85)||!set("pitch_speed",12)||!set("pitch_midi_target",1))return 1;
for(auto id:{"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled","doubler_enabled","chorus_enabled","delay_enabled","reverb_enabled"})if(!set(id,1))return 2;
constexpr int rate=48000,block=128;constexpr long long frames=3600LL*rate,blocks=frames/block;
p->prepareToPlay(rate,block);if(p->getLatencySamples()!=1200)return 3;AudioBuffer<float> b(2,block);MidiBuffer midi;double phase=0,peakUs=0,sum=0,peakAudio=0;long long overruns=0;unsigned rng=42;auto wall=std::chrono::steady_clock::now();const double budget=1e6*block/rate;
for(long long k=0;k<blocks;++k){midi.clear();if(k%375==0){midi.addEvent(MidiMessage::allNotesOff(1),0);midi.addEvent(MidiMessage::noteOn(1,57+int((k/375)%12),(uint8)100),0);}
if(k%3750==0){if(!set("pitch_amount",float(65+(k/3750)%36))||!set("macro_space",float((k/3750)%11)/10.f))return 4;}
for(int i=0;i<block;++i){double t=double(k*block+i)/rate;double hz=110.*std::exp2(double((k/375)%12)/12.)*(1.+.006*std::sin(6.28318530718*5*t));phase+=6.28318530718*hz/rate;if(phase>6.28318530718)phase-=6.28318530718;rng=1664525u*rng+1013904223u;float v=(k/75)%5==4?.025f*float(double(rng>>8)/16777216.-.5):.12f*float(std::sin(phase)+.25*std::sin(2*phase));b.setSample(0,i,v);b.setSample(1,i,v);}
auto start=std::chrono::steady_clock::now();p->processBlock(b,midi);double us=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count();sum+=us;peakUs=std::max(peakUs,us);overruns+=us>budget;
for(int ch=0;ch<2;++ch)for(int i=0;i<block;++i){double x=b.getSample(ch,i);if(!std::isfinite(x)||std::abs(x)>16)return 5;peakAudio=std::max(peakAudio,std::abs(x));}
if((k+1)%112500==0)std::cout<<"audio_minutes="<<double((k+1)*block)/rate/60<<",overruns="<<overruns<<",peak_audio="<<peakAudio<<std::endl;
}
std::cout<<"formants_enabled=1,frames="<<frames<<",blocks="<<blocks<<",mean_us="<<sum/blocks<<",peak_us="<<peakUs<<",budget_us="<<budget<<",overruns="<<overruns<<",wall_seconds="<<std::chrono::duration<double>(std::chrono::steady_clock::now()-wall).count()<<"\n";p->releaseResources();return 0;}
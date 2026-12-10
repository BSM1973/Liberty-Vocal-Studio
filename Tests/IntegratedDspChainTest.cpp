#include "Presets/PresetApply.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
using namespace liberty::presets;
static bool set(AudioProcessor& p,const char* id,float value){
 for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(raw);q&&q->getParameterID()==id){
  const auto r=q->getNormalisableRange();if(value<r.start||value>r.end)return false;
  q->setValueNotifyingHost(q->convertTo0to1(value));return true;
 }return false;
}
int main(){
 const auto bank=makeBank();if(bank.size()!=200)return 1;
 const std::array<const char*,9> stages{"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled","doubler_enabled","chorus_enabled","delay_enabled","reverb_enabled"};
 int cases=0;
 std::cout<<"rate,buffer,channels,mode,preset,latency_samples,peak,rms,tail_rms,p99_budget_pct,overruns\n";
 for(int ch:{1,2})for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512})for(int mode=0;mode<3;++mode){
  std::unique_ptr<AudioProcessor> p(createPluginFilter());
  auto layout=p->getBusesLayout();
  layout.inputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());
  layout.outputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());
  const auto& chain=bank[std::array<size_t,3>{0,79,199}[size_t(mode)]];
  if(!p->setBusesLayout(layout)||!apply(*p,chain))return 2;
  for(auto id:stages)if(!set(*p,id,1))return 3;
  if(!set(*p,"pitch_studio",mode?1.f:0.f)||!set(*p,"pitch_formants_qa",mode==2?1.f:0.f)||
     !set(*p,"pitch_analysis_enabled",1)||!set(*p,"pitch_midi_target",1)||
     !set(*p,"pitch_amount",75)||!set(*p,"pitch_mode",mode==2?1.f:0.f))return 4;
  p->prepareToPlay(sr,n);const int latency=mode?int(std::round(sr*.025)):0;
  if(p->getLatencySamples()!=latency)return 5;
  AudioBuffer<float> audio(ch,n);MidiBuffer midi;
  std::vector<double> times;times.reserve(size_t(std::ceil(sr*.36/n))+1);
  double phase=0,energy=0,tailEnergy=0,peak=0;long long count=0,tails=0;
  int overruns=0;const int blocks=int(std::ceil(sr*.36/n));
  for(int k=0;k<blocks;++k){
   midi.clear();
   if(k==0)midi.addEvent(MidiMessage::noteOn(1,57,(uint8)100),0);
   if(k==blocks/3){midi.addEvent(MidiMessage::noteOff(1,57),0);midi.addEvent(MidiMessage::noteOn(1,60,(uint8)100),n/2);}
   if(k==2*blocks/3)midi.addEvent(MidiMessage::allNotesOff(1),0);
   for(int i=0;i<n;++i){
    const double t=double(k*n+i)/sr;const double hz=t<.12?220.:261.6256;
    phase+=6.28318530718*hz/sr;if(phase>6.28318530718)phase-=6.28318530718;
    const double env=t<.02?t/.02:t<.22?1.:t<.24?(.24-t)/.02:0.;
    const float x=float(.2*env*(std::sin(phase)+.15*std::sin(phase*2)));
    for(int c=0;c<ch;++c)audio.setSample(c,i,x*(c==0?1.f:.85f));
   }
   const auto start=std::chrono::steady_clock::now();p->processBlock(audio,midi);
   const double ratio=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()*sr/n;
   if(k>=4){times.push_back(ratio);overruns+=ratio>1.;}
   if(p->getLatencySamples()!=latency)return 5;
   for(int c=0;c<ch;++c)for(int i=0;i<n;++i){
    const double x=audio.getSample(c,i);if(!std::isfinite(x)||std::abs(x)>8.)return 6;
    peak=std::max(peak,std::abs(x));
    if(double(k*n+i)/sr<.28){energy+=x*x;++count;}else{tailEnergy+=x*x;++tails;}
   }
  }
  p->releaseResources();
  if(energy<=1e-10||count==0||tails==0||times.empty())return 7;
  std::sort(times.begin(),times.end());
  std::cout<<sr<<","<<n<<","<<ch<<","<<mode<<","<<chain.id<<","<<latency<<","<<peak<<","<<std::sqrt(energy/count)<<","<<std::sqrt(tailEnergy/tails)<<","<<100.*times[size_t(.99*(times.size()-1))]<<","<<overruns<<"\n";
  ++cases;
 }
 std::cout<<"Integrated full-chain cases: "<<cases<<"\n";return cases==180?0:8;
}

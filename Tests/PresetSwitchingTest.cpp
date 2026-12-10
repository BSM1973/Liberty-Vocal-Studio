#include "Presets/PresetApply.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
static juce::RangedAudioParameter* find(juce::AudioProcessor& p,const char* id){
 for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&q->getParameterID()==id)return q;
 return nullptr;
}
int main(){
 std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());
 const auto bank=makeBank();if(bank.size()!=200)return 1;
 const std::array<const char*,6> ids{"pitch_root","pitch_scale","pitch_studio","pitch_formants_qa","pitch_midi_target","pitch_tuning"};
 std::array<juce::RangedAudioParameter*,6> params{};
 for(size_t i=0;i<ids.size();++i){params[i]=find(*p,ids[i]);if(!params[i])return 1;}
 params[0]->setValueNotifyingHost(params[0]->convertTo0to1(7));
 params[1]->setValueNotifyingHost(params[1]->convertTo0to1(2));
 params[2]->setValueNotifyingHost(0);
 std::array<float,6> saved{};for(size_t i=0;i<params.size();++i)saved[i]=params[i]->getValue();
 int recalls=0,boundaries=0;
 std::cout<<"rate,buffer,recalls,max_peak,max_sample_jump,max_switch_boundary_jump\n";
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){
  p->prepareToPlay(sr,n);juce::AudioBuffer<float> audio(2,n);juce::MidiBuffer midi;
  double phase=0;std::array<float,2> prev{};float maxJump=0,maxBoundary=0,maxPeak=0;int local=0;
  for(int pass=0;pass<2;++pass)for(size_t idx=0;idx<bank.size();++idx){
   // First pass preserves sequential coverage; reverse pass stresses the opposite direction.
   const auto& chain=bank[pass==0?idx:bank.size()-1-idx];
   if(!apply(*p,chain))return 2;
   for(size_t i=0;i<params.size();++i)if(params[i]->getValue()!=saved[i])return 3;
   if(p->getLatencySamples()!=0)return 3;
   for(int k=0;k<8;++k){
    for(int i=0;i<n;++i){phase+=6.28318530718*220/sr;if(phase>6.28318530718)phase-=6.28318530718;const float v=.12f*float(std::sin(phase)+.15*std::sin(phase*2));audio.setSample(0,i,v);audio.setSample(1,i,v);}
    p->processBlock(audio,midi);
    if(p->getLatencySamples()!=0)return 3;
    for(int i=0;i<n;++i)for(int ch=0;ch<2;++ch){
     const float x=audio.getSample(ch,i);if(!std::isfinite(x)||std::abs(x)>8)return 4;
     const float jump=std::abs(x-prev[size_t(ch)]);maxPeak=std::max(maxPeak,std::abs(x));maxJump=std::max(maxJump,jump);
     if(local>0&&k==0&&i==0){maxBoundary=std::max(maxBoundary,jump);if(jump>.5f){std::cerr<<"Switch boundary exceeded: "<<sr<<","<<n<<","<<chain.id<<","<<ch<<","<<jump<<"\n";return 5;}}
     prev[size_t(ch)]=x;
    }
   }
   if(local>0)++boundaries;++local;++recalls;
  }
  std::cout<<sr<<","<<n<<","<<local<<","<<maxPeak<<","<<maxJump<<","<<maxBoundary<<"\n";
  p->releaseResources();
 }
 std::cout<<"Preset recalls: "<<recalls<<"; switch boundaries: "<<boundaries<<"\n";
 return recalls==12000&&boundaries==11970?0:6;
}

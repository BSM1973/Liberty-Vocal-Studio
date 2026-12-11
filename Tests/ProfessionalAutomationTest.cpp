#include "Presets/PresetApply.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <set>
#include <vector>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
using namespace liberty::presets;
static bool set(AudioProcessor& p,const char* id,float raw){
 for(auto* a:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(a);q&&q->getParameterID()==id){
  q->setValueNotifyingHost(q->convertTo0to1(raw));return true;
 }return false;
}
int main(){
 const auto bank=makeBank();if(bank.size()!=200)return 1;
 const std::array<const char*,9> stages{"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled","doubler_enabled","chorus_enabled","delay_enabled","reverb_enabled"};
 int cases=0;long long writes=0,comparisons=0;
 for(int ch:{1,2})for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512})for(int mode=0;mode<3;++mode){
  std::unique_ptr<AudioProcessor> p(createPluginFilter());
  auto layout=p->getBusesLayout();layout.inputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());layout.outputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());
  if(!p->setBusesLayout(layout)||!apply(*p,bank[0]))return 2;
  for(auto id:stages)if(!set(*p,id,1))return 3;
  if(!set(*p,"pitch_studio",mode?1.f:0.f)||!set(*p,"pitch_formants_qa",mode==2?1.f:0.f)||!set(*p,"pitch_analysis_enabled",1))return 4;
  std::vector<RangedAudioParameter*> live;std::set<String> ids;int restart=0;
  for(auto* raw:p->getParameters()){
   auto* q=dynamic_cast<RangedAudioParameter*>(raw);if(!q||!ids.insert(q->getParameterID()).second)return 5;
   const bool requiresRestart=q->getParameterID()=="pitch_studio"||q->getParameterID()=="pitch_formants_qa";
   if(q->isAutomatable()==requiresRestart)return 6;
   if(requiresRestart)++restart;else live.push_back(q);
  }
  if(ids.size()!=97||restart!=2||live.size()!=95)return 7;
  p->prepareToPlay(sr,n);const int latency=mode?int(std::round(sr*.025)):0;
  AudioBuffer<float> audio(ch,n);MidiBuffer midi;double phase=0,energy=0,peak=0;bool valid=true;
  auto process=[&](){
   for(int i=0;i<n;++i){phase+=6.28318530718*224.5/sr;if(phase>6.28318530718)phase-=6.28318530718;const float x=.08f*float(std::sin(phase)+.12*std::sin(phase*2));for(int c=0;c<ch;++c)audio.setSample(c,i,x*(c==0?1.f:.85f));}
   p->processBlock(audio,midi);
   if(p->getLatencySamples()!=latency){valid=false;return;}
   for(int c=0;c<ch;++c)for(int i=0;i<n;++i){double x=audio.getSample(c,i);if(!std::isfinite(x)||std::abs(x)>8.){valid=false;return;}energy+=x*x;peak=std::max(peak,std::abs(x));}
  };
  for(int k=0;k<8;++k)process();
  for(auto* q:live){
   const float original=q->getValue();
   for(float target:{0.f,.5f,1.f,original}){
    q->setValueNotifyingHost(target);++writes;
    if(!std::isfinite(q->getValue())||q->getValue()<0.f||q->getValue()>1.f)return 8;
    process();process();
    if(!valid){std::cerr<<"Automation failure: "<<q->getParameterID()<<","<<sr<<","<<n<<","<<mode<<","<<target<<"\n";return 9;}
   }
   if(std::abs(q->getValue()-original)>1e-5f)return 10;
  }
  if(!valid||energy<=1e-10)return 11;
  MemoryBlock saved;p->getStateInformation(saved);
  std::unique_ptr<AudioProcessor> restored(createPluginFilter());restored->setStateInformation(saved.getData(),int(saved.getSize()));
  const auto& old=p->getParameters();const auto& next=restored->getParameters();if(old.size()!=next.size())return 12;
  for(int i=0;i<old.size();++i){
   auto* a=dynamic_cast<RangedAudioParameter*>(old[i]);auto* b=dynamic_cast<RangedAudioParameter*>(next[i]);
   if(!a||!b||a->getParameterID()!=b->getParameterID()||std::abs(a->getValue()-b->getValue())>1e-5f)return 13;
   ++comparisons;
  }
  p->releaseResources();++cases;
  std::cout<<sr<<","<<n<<","<<ch<<","<<mode<<","<<peak<<"\n";
 }
 std::cout<<"Automation cases: "<<cases<<"; parameter writes: "<<writes<<"; restored comparisons: "<<comparisons<<"\n";
 return cases==180&&writes==68400&&comparisons==17460?0:14;
}

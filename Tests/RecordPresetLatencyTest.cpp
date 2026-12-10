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
static bool set(AudioProcessor& p,const char* id,float raw){
 for(auto* par:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){
  q->setValueNotifyingHost(q->convertTo0to1(raw));return true;
 }return false;
}
int main(){
 const auto bank=makeBank();if(bank.size()!=200)return 1;
 const std::array<size_t,3> chosen{0,79,199};
 int dryCases=0,activeCases=0;
 std::cout<<"rate,max_buffer,channels,chain,blocks,p50_budget_pct,p95_budget_pct,p99_budget_pct,max_budget_pct,overruns,peak\n";
 for(int ch:{1,2})for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){
  std::unique_ptr<AudioProcessor> p(createPluginFilter());
  auto layout=p->getBusesLayout();layout.inputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());layout.outputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());
  if(!p->setBusesLayout(layout)||!set(*p,"pitch_studio",0)||!set(*p,"pitch_analysis_enabled",1))return 2;
  p->prepareToPlay(sr,n);if(p->getLatencySamples()!=0)return 3;
  AudioBuffer<float> impulse(ch,n);MidiBuffer midi;impulse.clear();for(int c=0;c<ch;++c)impulse.setSample(c,0,.25f);
  p->processBlock(impulse,midi);
  for(int c=0;c<ch;++c)for(int i=0;i<n;++i)if(std::abs(impulse.getSample(c,i)-(i==0?.25f:0.f))>1e-6f||!std::isfinite(impulse.getSample(c,i)))return 4;
  p->releaseResources();++dryCases;
  for(size_t index:chosen){
   if(!apply(*p,bank[index])||!set(*p,"pitch_analysis_enabled",1))return 5;
   p->prepareToPlay(sr,n);if(p->getLatencySamples()!=0)return 3;
   // Allocate host-side buffers before timing. Vary block lengths without exceeding prepared maximum.
   AudioBuffer<float> full(ch,n),half(ch,n/2),odd(ch,n-1);
   std::vector<double> ratios;ratios.reserve(size_t(std::ceil(sr*.25/(n/2)))+32);
   double phase=0,peak=0;int samples=0,blocks=0,overruns=0;
   while(samples<int(sr*.25)||blocks<48){
    auto& audio=blocks%3==0?full:blocks%3==1?half:odd;const int len=audio.getNumSamples();
    if(blocks==12&&!set(*p,"pitch_analysis_enabled",0))return 5;
    if(blocks==24&&!set(*p,"pitch_analysis_enabled",1))return 5;
    for(int i=0;i<len;++i){phase+=6.28318530718*224.5/sr;if(phase>6.28318530718)phase-=6.28318530718;const float x=.15f*float(std::sin(phase)+.12*std::sin(2*phase));for(int c=0;c<ch;++c)audio.setSample(c,i,x);}
    const auto start=std::chrono::steady_clock::now();p->processBlock(audio,midi);
    const double ratio=std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count()*sr/len;
    if(blocks>=8){ratios.push_back(ratio);overruns+=ratio>1.;}
    if(p->getLatencySamples()!=0)return 3;
    for(int c=0;c<ch;++c)for(int i=0;i<len;++i){const float x=audio.getSample(c,i);if(!std::isfinite(x)||std::abs(x)>8.f)return 6;peak=std::max(peak,double(std::abs(x)));}
    samples+=len;++blocks;
   }
   if(peak<1e-6||ratios.empty())return 7;
   std::sort(ratios.begin(),ratios.end());auto pct=[&](double q){return 100.*ratios[size_t(q*(ratios.size()-1))];};
   std::cout<<sr<<","<<n<<","<<ch<<","<<bank[index].id<<","<<ratios.size()<<","<<pct(.5)<<","<<pct(.95)<<","<<pct(.99)<<","<<pct(1.)<<","<<overruns<<","<<peak<<"\n";
   p->releaseResources();++activeCases;
  }
 }
 std::cout<<"Dry zero-latency cases: "<<dryCases<<"; active recording cases: "<<activeCases<<"\n";
 return dryCases==60&&activeCases==180?0:8;
}

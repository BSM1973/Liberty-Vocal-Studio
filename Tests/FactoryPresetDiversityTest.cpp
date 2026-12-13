#include "Presets/PresetApply.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <vector>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
int main(){
 const auto bank=makeBank();if(bank.size()!=200)return 1;
 std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());
 constexpr double sr=48000.;constexpr int block=128,frames=61440;
 std::vector<std::vector<double>> signatures;signatures.reserve(bank.size());
 // Gain-invariant comparison of actual DSP renders, not parameter names.
 // Vary pitch, spectral content, envelope, consonant-like noise and pauses.
 for(const auto& chain:bank){
  if(!apply(*p,chain))return 2;p->prepareToPlay(sr,block);
  juce::AudioBuffer<float> audio(2,block);juce::MidiBuffer midi;std::vector<double> sig;sig.reserve(frames/8);
  double phase=0,energy=0;unsigned rng=1769;
  for(int pos=0;pos<frames;pos+=block){
   for(int i=0;i<block;++i){const double t=(pos+i)/sr;const int syllable=int(t/.22);
    const double u=std::fmod(t,.22),env=t<.88?std::min(1.,u/.018)*std::min(1.,(.22-u)/.035):0.;
    const double f=syllable%3==0?130.:syllable%3==1?220.:315.;phase+=6.28318530718*f*(1+.012*std::sin(35*t))/sr;
    rng=1664525u*rng+1013904223u;const double noise=double(rng>>8)/16777216.-.5;
    const double a=syllable%2==0?.095:.21;double x=0;
    for(int h=1;h<=12;++h)x+=std::sin(phase*h)*(h==1?1.:((h%3==syllable%3)?.7:.2)/std::sqrt(double(h)));
    const float sample=float(a*env*(x+.10*noise+(u<.035?.6*noise:0.)));
    audio.setSample(0,i,sample);audio.setSample(1,i,sample);
   }
   p->processBlock(audio,midi);
   for(int i=0;i<block;++i)for(int c=0;c<2;++c){const float x=audio.getSample(c,i);if(!std::isfinite(x)||std::abs(x)>8)return 3;if((pos+i)%16==0){sig.push_back(x);energy+=double(x)*x;}}
  }
  p->releaseResources();if(energy<1e-8)return 4;
  const double norm=std::sqrt(energy);for(auto& x:sig)x/=norm;signatures.push_back(std::move(sig));
 }
 int similar=0;double globalMin=2.,genreMin=2.;
 for(size_t i=0;i<bank.size();++i){
  double nearest=2.;size_t index=i;double nearestGenre=2.;
  for(size_t j=0;j<bank.size();++j)if(i!=j){
   double d=0;for(size_t k=0;k<signatures[i].size();++k){const double x=signatures[i][k]-signatures[j][k];d+=x*x;}d=std::sqrt(d);
   if(d<nearest){nearest=d;index=j;}if(bank[i].genre==bank[j].genre)nearestGenre=std::min(nearestGenre,d);
  }
  globalMin=std::min(globalMin,nearest);genreMin=std::min(genreMin,nearestGenre);
  if(nearest<.05||nearestGenre<.10)++similar;
  std::cout<<"nearest,"<<bank[i].id<<","<<bank[index].id<<","<<nearest<<","<<nearestGenre<<"\n";
 }
 std::cout<<"gain_normalized_min_distance,"<<globalMin<<","<<genreMin<<",similar_chains,"<<similar<<"\n";
 return similar==0?0:5;
}

#include "Presets/PresetApply.h"
#include <memory>
#include <iostream>
#include <set>
#include <map>
#include <algorithm>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
int main(){std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());const auto bank=makeBank();int count=0;std::map<std::string,std::vector<double>> gains;
 std::cout<<"rate,buffer,chain,signal,input_rms,output_rms,peak,max_jump,tail_rms\n";
 for(double sr:{44100.,48000.,96000.})for(int n:{64,256})for(auto& chain:bank)for(int signal=0;signal<3;++signal){
  if(!apply(*p,chain))return 1;p->prepareToPlay(sr,n);juce::AudioBuffer<float> audio(2,n);juce::MidiBuffer midi;
  double input=0,out=0,tail=0,peak=0,jump=0,prev=0;int samples=0,tails=0;unsigned rng=42;double phase=0;
  for(int pos=0;pos<int(sr*.35);pos+=n){for(int i=0;i<n;++i){double t=(pos+i)/sr;double f=signal==0?110:signal==1?220:440;phase+=6.28318530718*f*(1+.004*std::sin(6.28318530718*5*t))/sr;rng=1664525u*rng+1013904223u;float noise=float(double(rng>>8)/16777216.-.5);double env=t<.02?t/.02:t<.16?1:t<.18?(.18-t)/.02:0;float x=float(.12*env*(std::sin(phase)+.35*std::sin(2*phase)+.12*std::sin(3*phase)+.08*noise));input+=x*x;audio.setSample(0,i,x);audio.setSample(1,i,x);}
   p->processBlock(audio,midi);for(int i=0;i<n;++i){float x=audio.getSample(0,i),y=audio.getSample(1,i);if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>8||std::abs(y)>8)return 2;peak=std::max(peak,double(std::max(std::abs(x),std::abs(y))));jump=std::max(jump,std::abs(x-prev));prev=x;out+=x*x;++samples;if(pos+i>sr*.22){tail+=x*x;++tails;}}}
  if(out<1e-8||samples==0||tails==0)return 3;std::cout<<sr<<","<<n<<","<<chain.id<<","<<signal<<","<<std::sqrt(input/samples)<<","<<std::sqrt(out/samples)<<","<<peak<<","<<jump<<","<<std::sqrt(tail/tails)<<"\n";gains[chain.id].push_back(10*std::log10(out/input));if(peak>=1.)return 5;p->releaseResources();++count;}
 std::cout<<"Rendered "<<count<<" synthetic preset cases\n";if(count!=3600||gains.size()!=200)return 4;double lo=100,hi=-100;for(auto& [id,v]:gains){if(v.size()!=18)return 6;std::sort(v.begin(),v.end());double med=(v[8]+v[9])*.5;lo=std::min(lo,med);hi=std::max(hi,med);std::cout<<"calibrated_median,"<<id<<","<<med<<"\n";}std::cout<<"calibrated_median_spread_db="<<hi-lo<<"\n";return hi-lo<=6.8040?0:7;}
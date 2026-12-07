#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
#include <chrono>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 for(int channels:{1,2}){auto layout=p->getBusesLayout();layout.inputBuses.set(0,channels==1?AudioChannelSet::mono():AudioChannelSet::stereo());layout.outputBuses.set(0,channels==1?AudioChannelSet::mono():AudioChannelSet::stereo());if(!p->setBusesLayout(layout))return 1;
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){
  AudioBuffer<float> b(channels,n);MidiBuffer midi;
  for(bool active:{false,true}){for(auto id:{"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled"})if(!set(id,active?1.f:0.f))return 2;
   p->prepareToPlay(sr,n);b.clear();for(int c=0;c<channels;++c)b.setSample(c,0,.25f);p->processBlock(b,midi);
   if(p->getLatencySamples()!=0||std::abs(b.getSample(0,0))<1e-8f)return 3;if(!active){if(std::abs(b.getSample(0,0)-.25f)>1e-6f)return 4;for(int i=1;i<n;++i)if(std::abs(b.getSample(0,i))>1e-6f)return 5;}
   double total=0,maxTime=0;const int loops=256;
   for(int k=0;k<loops;++k){for(int i=0;i<n;++i){float x=.3f*float(std::sin(6.28318530718*997*(k*n+i)/sr));for(int c=0;c<channels;++c)b.setSample(c,i,x);}
    auto start=std::chrono::steady_clock::now();p->processBlock(b,midi);double us=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count();if(k>=16){total+=us;maxTime=std::max(maxTime,us);}for(int i=0;i<n;++i)if(!std::isfinite(b.getSample(0,i)))return 6;}
   double budget=1e6*n/sr;std::cout<<channels<<","<<sr<<","<<n<<","<<active<<","<<p->getLatencySamples()<<","<<total/(loops-16)<<","<<maxTime<<","<<budget<<"\n";p->releaseResources();
  }
 }}return 0;}
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){
  for(const char* id:{"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled"})if(!set(id,1))return 1;
  p->prepareToPlay(sr,n);AudioBuffer<float> b(2,n);MidiBuffer midi;float previous=0;
  for(int block=0;block<120;++block){if(!set("eq_low",block%2?12.f:-12.f)||!set("macro_color",block%2?1.f:0.f)||!set("compressor_ratio",block%2?20.f:1.f))return 2;
   for(int i=0;i<n;++i){const float x=.15f*float(std::sin(6.28318530718*250*(block*n+i)/sr));b.setSample(0,i,x);b.setSample(1,i,x);}p->processBlock(b,midi);
   for(int i=0;i<n;++i){float x=b.getSample(0,i);if(!std::isfinite(x)||std::abs(x)>4.f||std::abs(x-b.getSample(1,i))>1e-5f||std::abs(x-previous)>1.f)return 3;previous=x;}
  }p->releaseResources();
 }return 0;}
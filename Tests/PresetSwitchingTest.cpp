#include "Presets/PresetApply.h"
#include <memory>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
static juce::RangedAudioParameter* find(juce::AudioProcessor& p,const char* id){for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&q->getParameterID()==id)return q;return nullptr;}
int main(){std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());auto bank=makeBank();int cases=0;
 for(double sr:{44100.,48000.,96000.})for(int n:{32,128,512}){auto* root=find(*p,"pitch_root");auto* scale=find(*p,"pitch_scale");auto* mode=find(*p,"pitch_studio");if(!root||!scale||!mode)return 1;root->setValueNotifyingHost(root->convertTo0to1(7));scale->setValueNotifyingHost(scale->convertTo0to1(2));mode->setValueNotifyingHost(0);auto r=root->getValue(),s=scale->getValue(),m=mode->getValue();
 p->prepareToPlay(sr,n);juce::AudioBuffer<float> audio(2,n);juce::MidiBuffer midi;double phase=0;float prev=0,maxJump=0;for(auto& chain:bank){if(!apply(*p,chain))return 2;if(root->getValue()!=r||scale->getValue()!=s||mode->getValue()!=m||p->getLatencySamples()!=0)return 3;for(int k=0;k<8;++k){for(int i=0;i<n;++i){phase+=6.28318530718*220/sr;if(phase>6.28318530718)phase-=6.28318530718;float v=.12f*float(std::sin(phase)+.15*std::sin(phase*2));audio.setSample(0,i,v);audio.setSample(1,i,v);}p->processBlock(audio,midi);for(int i=0;i<n;++i){float x=audio.getSample(0,i),y=audio.getSample(1,i);if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>8||std::abs(y)>8)return 4;maxJump=std::max(maxJump,std::abs(x-prev));prev=x;}}++cases;}std::cout<<sr<<","<<n<<",200,max_sample_jump="<<maxJump<<"\n";p->releaseResources();}
 std::cout<<"Preset switching cases: "<<cases<<"\n";return 0;}
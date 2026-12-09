#include "Presets/PresetApply.h"
#include <memory>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
int main(){std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());auto bank=makeBank();int n=0;for(auto& chain:bank){if(!apply(*p,chain)){std::cerr<<"Invalid "<<chain.id<<"\n";return 1;}for(auto& s:chain.settings){bool found=false;for(auto* raw:p->getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&q->getParameterID()==juce::String(s.id.data(),s.id.size())){if(std::abs(q->getValue()-q->convertTo0to1(s.value))>.003f)return 2;found=true;}if(!found)return 3;}
p->prepareToPlay(48000,128);juce::AudioBuffer<float> audio(2,128);juce::MidiBuffer midi;double energy=0;for(int k=0;k<64;++k){for(int i=0;i<128;++i){float v=.12f*float(std::sin(6.28318530718*220*(128*k+i)/48000.));audio.setSample(0,i,v);audio.setSample(1,i,v);}p->processBlock(audio,midi);for(int ch=0;ch<2;++ch)for(int i=0;i<128;++i){float v=audio.getSample(ch,i);if(!std::isfinite(v)||std::abs(v)>8)return 4;energy+=v*v;}}if(energy<1e-8)return 5;p->releaseResources();++n;}std::cout<<"Loaded and rendered "<<n<<" chains\n";return 0;}
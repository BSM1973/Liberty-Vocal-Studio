#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
if(!set("pitch_studio",1)||!set("pitch_formants_qa",1)||!set("pitch_amount",100))return 1;
for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,128,512}){p->prepareToPlay(sr,n);if(p->getLatencySamples()!=int(std::round(sr*.025)))return 2;AudioBuffer<float> b(2,n);MidiBuffer m;double phase=0,energy=0;unsigned rng=42;for(int pos=0;pos<int(sr*.55);pos+=n){for(int i=0;i<n;++i){double t=(pos+i)/sr;phase+=6.28318530718*(t<.25?113:224)/sr;rng=1664525u*rng+1013904223u;float v=t>.42?.02f*float(double(rng>>8)/16777216.-.5):.15f*float(std::sin(phase)+.3*std::sin(2*phase)+.12*std::sin(3*phase));b.setSample(0,i,v);b.setSample(1,i,v);}p->processBlock(b,m);for(int i=0;i<n;++i){float v=b.getSample(0,i);if(!std::isfinite(v)||std::abs(v)>8.01f||std::abs(v-b.getSample(1,i))>1e-5)return 3;if(pos+i>sr*.15)energy+=v*v;}}if(energy<1e-7)return 4;std::cout<<sr<<","<<n<<","<<energy<<"\n";p->releaseResources();}
return 0;}
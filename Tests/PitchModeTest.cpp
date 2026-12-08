#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512})for(int mode:{0,1}){if(!set("pitch_studio",float(mode))||!set("pitch_amount",0))return 1;p->prepareToPlay(sr,n);int expected=mode?int(std::round(sr*.015)):0;if(p->getLatencySamples()!=expected)return 2;AudioBuffer<float> b(2,n);MidiBuffer midi;float peak=0;int peakAt=-1;for(int pos=0;pos<expected+2*n;pos+=n){b.clear();if(pos==0){b.setSample(0,0,.5f);b.setSample(1,0,.5f);}p->processBlock(b,midi);for(int i=0;i<n;++i){float x=b.getSample(0,i);if(!std::isfinite(x)||std::abs(x-b.getSample(1,i))>1e-6f)return 3;if(std::abs(x)>peak){peak=std::abs(x);peakAt=pos+i;}}}if(std::abs(peakAt-expected)>1||peak<.24f)return 4;p->releaseResources();}
 return 0;}
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());
 for(auto shape:{std::pair<int,int>{1,1},{1,2},{2,2}}){auto l=p->getBusesLayout();l.inputBuses.set(0,shape.first==1?AudioChannelSet::mono():AudioChannelSet::stereo());l.outputBuses.set(0,shape.second==1?AudioChannelSet::mono():AudioChannelSet::stereo());if(!p->setBusesLayout(l))return 1;
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){p->prepareToPlay(sr,n);AudioBuffer<float> b(shape.second,n);MidiBuffer midi;b.clear();b.setSample(0,0,.2f);if(shape.first==2)b.setSample(1,0,-.1f);p->processBlock(b,midi);if(p->getLatencySamples()!=0||std::abs(b.getSample(0,0)-.2f)>1e-6f)return 2;if(shape.second==2&&std::abs(b.getSample(1,0)-(shape.first==1?.2f:-.1f))>1e-6f)return 3;for(int c=0;c<shape.second;++c)for(int i=1;i<n;++i)if(std::abs(b.getSample(c,i))>1e-6f)return 4;p->releaseResources();}
 }return 0;}
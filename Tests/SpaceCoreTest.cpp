#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 for(auto shape:{std::pair<int,int>{1,1},{1,2},{2,2}}){auto l=p->getBusesLayout();l.inputBuses.set(0,shape.first==1?AudioChannelSet::mono():AudioChannelSet::stereo());l.outputBuses.set(0,shape.second==1?AudioChannelSet::mono():AudioChannelSet::stereo());if(!p->setBusesLayout(l))return 1;
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){for(auto id:{"doubler_enabled","chorus_enabled","delay_enabled","reverb_enabled"})if(!set(id,1))return 2;
  for(float space:{0.f,.5f}){if(!set("macro_space",space)||!set("macro_width",.5f))return 3;p->prepareToPlay(sr,n);AudioBuffer<float> b(shape.second,n);MidiBuffer midi;double tail=0;int samples=int(sr*.12);
   for(int pos=0;pos<samples;pos+=n){b.clear();if(pos==0)for(int c=0;c<shape.first;++c)b.setSample(c,0,.2f);p->processBlock(b,midi);if(p->getLatencySamples()!=0)return 4;for(int i=0;i<n;++i)for(int c=0;c<shape.second;++c){float v=b.getSample(c,i);if(!std::isfinite(v))return 5;if(pos==0&&i==0&&std::abs(v-.2f)>1e-6f)return 6;if(pos+i>0)tail+=v*v;}}
   if(space==0.f&&tail>1e-10)return 7;if(space>.0f&&tail<1e-9)return 8;p->releaseResources();
  }
 }}return 0;}
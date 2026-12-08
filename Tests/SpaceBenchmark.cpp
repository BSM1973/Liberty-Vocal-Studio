#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <chrono>
#include <iostream>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());
 auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 for(auto shape:{std::pair<int,int>{1,1},{1,2},{2,2}}){auto l=p->getBusesLayout();l.inputBuses.set(0,shape.first==1?AudioChannelSet::mono():AudioChannelSet::stereo());l.outputBuses.set(0,shape.second==1?AudioChannelSet::mono():AudioChannelSet::stereo());if(!p->setBusesLayout(l))return 1;
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512})for(bool on:{false,true}){
 for(auto id:{"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled","doubler_enabled","chorus_enabled","delay_enabled","reverb_enabled"})if(!set(id,on?1.f:0.f))return 2;
 p->prepareToPlay(sr,n);AudioBuffer<float> b(shape.second,n);MidiBuffer midi;b.clear();for(int c=0;c<shape.first;++c)b.setSample(c,0,.2f);p->processBlock(b,midi);if(p->getLatencySamples()!=0||std::abs(b.getSample(0,0))<1e-8f)return 3;
 double total=0,peak=0;int overrun=0;int loops=std::max(256,int(sr*.30/n));
 for(int k=0;k<loops;++k){b.clear();for(int i=0;i<n;++i){float x=.25f*float(std::sin(6.28318530718*237*(k*n+i)/sr));for(int c=0;c<shape.first;++c)b.setSample(c,i,x);}
 auto start=std::chrono::steady_clock::now();p->processBlock(b,midi);double us=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count();if(k>=16){total+=us;peak=std::max(peak,us);if(us>1e6*n/sr)++overrun;}
 for(int c=0;c<shape.second;++c)for(int i=0;i<n;++i)if(!std::isfinite(b.getSample(c,i)))return 4;}
 std::cout<<shape.first<<","<<shape.second<<","<<sr<<","<<n<<","<<on<<","<<p->getLatencySamples()<<","<<total/(loops-16)<<","<<peak<<","<<1e6*n/sr<<","<<overrun<<"\n";p->releaseResources();
 }}return 0;}
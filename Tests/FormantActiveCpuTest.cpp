#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <chrono>
#include <cmath>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
std::cout<<"rate,buffer,channels,formants,latency_samples,mean_us,max_us,budget_us,overruns\n";
for(int ch:{1,2}){auto layout=p->getBusesLayout();layout.inputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());layout.outputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());if(!p->setBusesLayout(layout))return 1;
for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512})for(int formants:{0,1}){if(!set("pitch_studio",1)||!set("pitch_formants_qa",float(formants))||!set("pitch_amount",100)||!set("pitch_mode",1))return 2;p->prepareToPlay(sr,n);int latency=p->getLatencySamples();if(latency!=int(std::round(sr*.025)))return 3;
AudioBuffer<float> audio(ch,n);MidiBuffer midi;double sum=0,peak=0,budget=1e6*n/sr;int measured=0,overruns=0;int blocks=std::max(256,int(sr*.4/n));for(int k=0;k<blocks;++k){for(int i=0;i<n;++i){double phase=6.28318530718*224.5*(k*n+i)/sr;float v=.3f*float(std::sin(phase)+.12*std::sin(2*phase));for(int c=0;c<ch;++c)audio.setSample(c,i,v);}auto start=std::chrono::steady_clock::now();p->processBlock(audio,midi);double us=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count();if(k>=16){++measured;sum+=us;peak=std::max(peak,us);overruns+=us>budget;}for(int c=0;c<ch;++c)for(int i=0;i<n;++i)if(!std::isfinite(audio.getSample(c,i)))return 4;}
std::cout<<sr<<","<<n<<","<<ch<<","<<formants<<","<<latency<<","<<sum/measured<<","<<peak<<","<<budget<<","<<overruns<<"\n";p->releaseResources();}
}return 0;}
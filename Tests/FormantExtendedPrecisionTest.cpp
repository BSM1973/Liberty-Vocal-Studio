#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <vector>
#include <cmath>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
static double peakHz(const std::vector<float>& x,double sr,double target){
 double best=0,hz=0;for(double cents=-90;cents<=90;cents+=1){double f=target*std::exp2(cents/1200),re=0,im=0,phase=0,step=6.28318530718*f/sr;for(size_t i=0;i<x.size();++i){double w=.5-.5*std::cos(6.28318530718*i/(x.size()-1));re+=x[i]*w*std::cos(phase);im+=x[i]*w*std::sin(phase);phase+=step;}double e=re*re+im*im;if(e>best){best=e;hz=f;}}return hz;}
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 if(!set("pitch_studio",1)||!set("pitch_formants_qa",1)||!set("pitch_mode",1)||!set("pitch_speed",5)||!set("pitch_amount",100)||!set("pitch_humanize",0))return 1;
 std::cout<<"sample_rate,buffer,target_hz,input_cents,output_hz,output_cents\n";int fails=0,total=0;for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int block:{32,128,512})for(double target:{82.406889,110.,164.813778,220.,329.627557,440.,659.255114})for(double detune:{-40.,-20.,20.,40.}){p->prepareToPlay(sr,block);AudioBuffer<float> b(2,block);MidiBuffer midi;double input=target*std::exp2(detune/1200);std::vector<float> output;int totalSamples=int(sr*.85);for(int pos=0;pos<totalSamples;pos+=block){for(int i=0;i<block;++i){double phase=6.28318530718*input*(pos+i)/sr;float v=.22f*float(std::sin(phase)+.35*std::sin(2*phase)+.18*std::sin(3*phase)+.09*std::sin(4*phase));b.setSample(0,i,v);b.setSample(1,i,v);}p->processBlock(b,midi);for(int i=0;i<block;++i){float v=b.getSample(0,i);if(!std::isfinite(v))return 2;if(pos+i>int(sr*.45)&&((pos+i)%4==0))output.push_back(v);}}
 double measured=peakHz(output,sr/4,target),error=1200*std::log2(measured/target);++total;if(std::abs(error)>5||std::abs(error)>=std::abs(detune))++fails;std::cout<<sr<<","<<block<<","<<target<<","<<detune<<","<<measured<<","<<error<<"\n";p->releaseResources();}
 std::cout<<"Pass "<<total-fails<<"/"<<total<<" (target <=5 cents and improvement)\n";return fails?3:0;}
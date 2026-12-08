#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){std::unique_ptr<AudioProcessor> p(createPluginFilter());auto set=[&](const char* id,float raw){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;};
 if(!p->acceptsMidi()||!set("pitch_studio",1)||!set("pitch_midi_target",1))return 1;
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){p->prepareToPlay(sr,n);AudioBuffer<float> b(2,n);MidiBuffer m;for(int k=0;k<200;++k){m.clear();if(k%20==0)m.addEvent(MidiMessage::noteOn(1,60+k/20,(uint8)100),n/2);if(k%20==19)m.addEvent(MidiMessage::allNotesOff(1),n/2);
 if(!set("pitch_amount",float(k%101))||!set("pitch_speed",1.f+float(k%100))||!set("pitch_humanize",float(k%101)))return 2;
 for(int i=0;i<n;++i){float x=.15f*float(std::sin(6.28318530718*261.6256*(k*n+i)/sr));b.setSample(0,i,x);b.setSample(1,i,x);}p->processBlock(b,m);for(int i=0;i<n;++i)if(!std::isfinite(b.getSample(0,i))||std::abs(b.getSample(0,i)-b.getSample(1,i))>1e-5f)return 3;}p->releaseResources();}
 MemoryBlock blob;p->getStateInformation(blob);std::unique_ptr<AudioProcessor> q(createPluginFilter());q->setStateInformation(blob.getData(),int(blob.getSize()));for(auto* par:q->getParameters())if(auto* r=dynamic_cast<RangedAudioParameter*>(par);r&&r->getParameterID()=="pitch_midi_target")return r->getValue()>.5f?0:4;return 5;}
#include "LanguageTestHelper.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
template<class T> static T* find(Component& c,const String& id){if(auto* p=dynamic_cast<T*>(&c);p&&p->getComponentID()==id)return p;for(int i=0;i<c.getNumChildComponents();++i)if(auto* p=find<T>(*c.getChildComponent(i),id))return p;return nullptr;}
static bool set(AudioProcessor& p,const char* id,float raw){for(auto* r:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(r);q&&q->getParameterID()==id){q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}return false;}
static void pump(){Thread::sleep(80);Timer::callPendingTimersSynchronously();}
int main(){ScopedJuceInitialiser_GUI gui;std::unique_ptr<AudioProcessor> p(createPluginFilter());p->prepareToPlay(48000,128);
 std::unique_ptr<AudioProcessorEditor> e(p->createEditor());auto* mode=find<ComboBox>(*e,"pitch_studio");auto* midi=find<ToggleButton>(*e,"pitch_midi_target");if(!mode||!midi)return 1;
 if(p->getLatencySamples()!=0)return 2;mode->setSelectedId(2,sendNotificationSync);pump();if(p->getLatencySamples()!=1200)return 3;
 midi->setToggleState(true,sendNotificationSync);if(!set(*p,"pitch_amount",100)||!set(*p,"pitch_speed",5))return 4;
 AudioBuffer<float> b(2,128);MidiBuffer m;double phase=0;int crossings=0;float prev=0;
 for(int k=0;k<450;++k){m.clear();if(k==0)m.addEvent(MidiMessage::noteOn(1,72,(uint8)100),0);
 for(int i=0;i<128;++i){phase+=6.28318530718*261.625565/48000.;float x=.12f*float(std::sin(phase));b.setSample(0,i,x);b.setSample(1,i,x);}p->processBlock(b,m);
 for(int i=0;i<128;++i){float x=b.getSample(0,i);if(!std::isfinite(x))return 5;if(k>=300&&prev<=0&&x>0)++crossings;prev=x;}}
 const double hz=crossings*48000./(150*128);std::cout<<"MIDI octave render Hz="<<hz<<"\n";if(hz<440||hz>600)return 6;
 mode->setSelectedId(1,sendNotificationSync);pump();if(p->getLatencySamples()!=0)return 7;m.clear();m.addEvent(MidiMessage::allNotesOff(1),0);b.clear();b.setSample(0,0,.25f);b.setSample(1,0,.25f);p->processBlock(b,m);if(std::abs(b.getSample(0,0)-.25f)>1e-6f)return 8;
 mode->setSelectedId(2,sendNotificationSync);pump();if(p->getLatencySamples()!=1200)return 9;
 e.reset();p->releaseResources();std::cout<<"Live Record/Studio/Record/Studio switching without prepareToPlay passed.\n";return 0;
}

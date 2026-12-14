#include <juce_audio_utils/juce_audio_utils.h>
#include <cmath>
#include <iostream>
#include <memory>
using namespace juce;

static AudioProcessorParameter* named(AudioPluginInstance& p,const String& name){
 for(auto* q:p.getParameters())if(q->getName(128)==name)return q;
 return nullptr;
}
template<class T>static T* componentById(Component& root,const String& id){
 if(auto* p=dynamic_cast<T*>(&root);p&&p->getComponentID()==id)return p;
 for(int i=0;i<root.getNumChildComponents();++i)if(auto* p=componentById<T>(*root.getChildComponent(i),id))return p;
 return nullptr;
}
static bool impulse(AudioPluginInstance& p,int channels,int block,float expected){
 AudioBuffer<float> audio(channels,block);MidiBuffer midi;audio.clear();
 for(int c=0;c<channels;++c)audio.setSample(c,0,.25f);
 p.processBlock(audio,midi);
 for(int c=0;c<channels;++c)for(int i=0;i<block;++i){
  const float x=audio.getSample(c,i);
  if(!std::isfinite(x)||std::abs(x-(i==0?expected:0.f))>2e-4f)return false;
 }
 return true;
}
int main(int argc,char** argv){
 if(argc!=2)return 1;
 ScopedJuceInitialiser_GUI gui;
 const File bundle=File::getCurrentWorkingDirectory().getChildFile(String::fromUTF8(argv[1]));
 if(!bundle.exists()){std::cerr<<"Missing VST3 bundle: "<<bundle.getFullPathName()<<"\n";return 2;}
 AudioPluginFormatManager manager;
 manager.addFormat(new VST3PluginFormat());
 OwnedArray<PluginDescription> descriptions;
 manager.getFormat(0)->findAllTypesForFile(descriptions,bundle.getFullPathName());
 if(descriptions.isEmpty()){std::cerr<<"No VST3 class discovered\n";return 3;}
 const PluginDescription* description=nullptr;
 for(auto* d:descriptions)if(d->name.containsIgnoreCase("LIBERTY VOCAL STUDIO")&&!d->isInstrument){description=d;break;}
 if(!description)return 4;
 int cases=0;
 for(double rate:{44100.,48000.,96000.})for(int block:{32,128,512}){
  String error;
  auto p=manager.createPluginInstance(*description,rate,block,error);
  if(!p){std::cerr<<"Instantiation: "<<error<<"\n";return 5;}
  auto buses=p->getBusesLayout();
  if(buses.inputBuses.isEmpty()||buses.outputBuses.isEmpty())return 6;
  buses.inputBuses.set(0,AudioChannelSet::stereo());buses.outputBuses.set(0,AudioChannelSet::stereo());
  if(!p->setBusesLayout(buses))return 7;
  auto* gain=named(*p,"Input Gain");auto* output=named(*p,"Output Gain");
  if(!gain||!output||!gain->isAutomatable()||!output->isAutomatable())return 8;
  gain->setValueNotifyingHost(.5f);output->setValueNotifyingHost(.5f);
  p->prepareToPlay(rate,block);
  if(p->getLatencySamples()!=0||!impulse(*p,2,block,.25f))return 9;
  p->releaseResources();
  gain->setValueNotifyingHost(.625f);
  MemoryBlock saved;p->getStateInformation(saved);if(saved.getSize()==0)return 10;
  auto restored=manager.createPluginInstance(*description,rate,block,error);
  if(!restored||!restored->setBusesLayout(buses))return 11;
  restored->setStateInformation(saved.getData(),int(saved.getSize()));
  auto* recalled=named(*restored,"Input Gain");
  if(!recalled||std::abs(recalled->getValue()-.625f)>1e-4f)return 12;
  restored->prepareToPlay(rate,block);
  if(restored->getLatencySamples()!=0||!impulse(*restored,2,block,.25f*std::pow(10.f,6.f/20.f)))return 13;
  restored->releaseResources();
  if(!p->hasEditor())return 14;
  std::unique_ptr<AudioProcessorEditor> editor(p->createEditorIfNeeded());
  if(!editor||editor->getWidth()<=0||editor->getHeight()<=0)return 15;
  editor.reset();
  std::cout<<"VST3 binary host case: "<<rate<<","<<block<<",parameters="<<p->getParameters().size()<<"\n";
  ++cases;
 }
 // Exercise MIDI through the shipping VST3 wrapper, not only the linked processor.
 String midiError;
 auto routed=manager.createPluginInstance(*description,48000.,128,midiError);
 if(!routed){std::cerr<<"VST3 MIDI instantiation: "<<midiError<<"\n";return 17;}
 if(!routed->acceptsMidi()){std::cerr<<"VST3 class does not advertise MIDI input\n";return 18;}
 auto midiBuses=routed->getBusesLayout();
 if(midiBuses.inputBuses.isEmpty()||midiBuses.outputBuses.isEmpty())return 19;
 midiBuses.inputBuses.set(0,AudioChannelSet::stereo());midiBuses.outputBuses.set(0,AudioChannelSet::stereo());
 if(!routed->setBusesLayout(midiBuses))return 20;
 routed->prepareToPlay(48000.,128);
 std::unique_ptr<AudioProcessorEditor> routedEditor(routed->createEditorIfNeeded());
 if(!routedEditor)return 21;
 auto* mode=componentById<ComboBox>(*routedEditor,"pitch_studio");
 auto* target=componentById<ToggleButton>(*routedEditor,"pitch_midi_target");
 if(!mode||!target)return 22;
 mode->setSelectedId(2,sendNotificationSync);
 target->setToggleState(true,sendNotificationSync);
 Thread::sleep(120);Timer::callPendingTimersSynchronously();
 if(routed->getLatencySamples()!=1200){std::cerr<<"VST3 Studio latency did not update live: "<<routed->getLatencySamples()<<"\n";return 23;}
 AudioBuffer<float> audio(2,128);MidiBuffer midi;double phase=0;int crossings=0;float previous=0;
 for(int k=0;k<450;++k){
  midi.clear();if(k==0)midi.addEvent(MidiMessage::noteOn(1,72,(uint8)100),0);
  for(int i=0;i<128;++i){phase+=6.28318530718*261.625565/48000.;float x=.12f*float(std::sin(phase));audio.setSample(0,i,x);audio.setSample(1,i,x);}
  routed->processBlock(audio,midi);
  for(int i=0;i<128;++i){float x=audio.getSample(0,i);if(!std::isfinite(x))return 24;if(k>=300&&previous<=0&&x>0)++crossings;previous=x;}
 }
 const double midiHz=crossings*48000./(150*128);
 std::cout<<"VST3-routed MIDI target render Hz="<<midiHz<<"\n";
 if(midiHz<440.||midiHz>600.)return 25;
 routedEditor.reset();routed->releaseResources();
 std::cout<<"VST3 native binary cases: "<<cases<<" plus MIDI host routing\n";return cases==9?0:16;
}

#include "LanguageTestHelper.h"
#include "Presets/PresetApply.h"
#include <memory>
#include <cmath>
#include <iostream>
#include <type_traits>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
using namespace liberty::presets;

template<class T> static T* find(Component& c,const String& name={}){
 if(auto* p=dynamic_cast<T*>(&c);p&&p->isVisible()){
  if constexpr(std::is_same_v<T,TextButton>){if(p->getButtonText()==name)return p;}else return p;
 }
 for(int i=0;i<c.getNumChildComponents();++i)if(c.getChildComponent(i)->isVisible())
  if(auto* p=find<T>(*c.getChildComponent(i),name))return p;
 return nullptr;
}
static bool click(Component& c,const String& n){auto* b=find<TextButton>(c,n);if(!b||!b->onClick||!b->isEnabled())return false;b->onClick();return true;}
static RangedAudioParameter* param(AudioProcessor& p,const String& id){
 for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(raw);q&&q->getParameterID()==id)return q;
 return nullptr;
}
static bool set(AudioProcessor& p,const String& id,float raw){auto* q=param(p,id);if(!q)return false;q->setValueNotifyingHost(q->convertTo0to1(raw));return true;}
int main(){
 ScopedJuceInitialiser_GUI gui;
 auto bank=makeBank();if(bank.size()!=200)return 1;
 std::unique_ptr<AudioProcessor> p(createPluginFilter());
 if(!set(*p,"pitch_root",7)||!set(*p,"pitch_scale",2)||!set(*p,"pitch_studio",0))return 2;
 p->prepareToPlay(48000,64);
 std::unique_ptr<AudioProcessorEditor> e(p->createEditor());e->setVisible(true);if(!selectEnglish(*e))return 90;
 if(!click(*e,"Presets"))return 3;
 auto* list=find<ListBox>(*e);
 if(!list||!list->getModel()||list->getModel()->getNumRows()!=200)return 4;
 StringArray favorites,recent;int compared=0,rendered=0;
 for(size_t i=0;i<bank.size();++i){
  const auto id=String(bank[i].id);
  list->selectRow(int(i));
  if(list->getSelectedRow()!=int(i))return 5;
  if(i%10==0){if(!click(*e,"Toggle favorite"))return 6;favorites.add(id);}
  if(!click(*e,"Load chain"))return 7;
  recent.insert(0,id);if(recent.size()>30)recent.remove(30);
  for(auto& setting:bank[i].settings){
   auto* q=param(*p,String(setting.id.data(),setting.id.size()));
   if(!q||std::abs(q->getValue()-q->convertTo0to1(setting.value))>.003f)return 8;
  }
  // An intentional post-load edit must survive a host state round trip too.
  if(i%10==0&&!set(*p,"output",-1.5f))return 9;
  MemoryBlock saved;p->getStateInformation(saved);
  auto xml=AudioProcessor::getXmlFromBinary(saved.getData(),int(saved.getSize()));
  if(!xml||xml->getStringAttribute("factoryPresetId")!=id||
     xml->getStringAttribute("factoryFavorites")!=favorites.joinIntoString(",")||
     xml->getStringAttribute("factoryRecent")!=recent.joinIntoString(","))return 10;
  std::unique_ptr<AudioProcessor> q(createPluginFilter());q->setStateInformation(saved.getData(),int(saved.getSize()));
  for(auto* raw:p->getParameters())if(auto* a=dynamic_cast<RangedAudioParameter*>(raw)){
   auto* b=param(*q,a->getParameterID());
   if(!b||std::abs(a->getValue()-b->getValue())>1e-5f){std::cerr<<"State mismatch "<<id<<","<<a->getParameterID()<<"\n";return 11;}
   ++compared;
  }
  MemoryBlock restored;q->getStateInformation(restored);
  auto copy=AudioProcessor::getXmlFromBinary(restored.getData(),int(restored.getSize()));
  if(!copy||copy->getStringAttribute("factoryPresetId")!=id||
     copy->getStringAttribute("factoryFavorites")!=favorites.joinIntoString(",")||
     copy->getStringAttribute("factoryRecent")!=recent.joinIntoString(","))return 12;
  q->prepareToPlay(48000,64);if(q->getLatencySamples()!=0)return 13;
  AudioBuffer<float> audio(2,64);MidiBuffer midi;double energy=0;
  for(int k=0;k<32;++k){
   for(int j=0;j<64;++j){float v=.12f*float(std::sin(6.28318530718*220*(k*64+j)/48000.));audio.setSample(0,j,v);audio.setSample(1,j,v);}
   q->processBlock(audio,midi);
   for(int ch=0;ch<2;++ch)for(int j=0;j<64;++j){const float x=audio.getSample(ch,j);if(!std::isfinite(x)||std::abs(x)>8)return 14;energy+=double(x)*x;}
  }
  if(energy<1e-10)return 15;q->releaseResources();++rendered;
 }
 std::cout<<"Preset state round trips: "<<rendered<<"; parameter comparisons: "<<compared<<"; favorites: "<<favorites.size()<<"; recent: "<<recent.size()<<"\n";
 e.reset();p->releaseResources();return rendered==200&&favorites.size()==20&&recent.size()==30?0:16;
}

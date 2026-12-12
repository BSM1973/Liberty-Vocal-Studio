#include "LanguageTestHelper.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
static TextButton* findButton(Component& root,const String& n){if(auto* b=dynamic_cast<TextButton*>(&root);b&&b->isVisible()&&b->getButtonText()==n)return b;for(int i=0;i<root.getNumChildComponents();++i)if(root.getChildComponent(i)->isVisible())if(auto* b=findButton(*root.getChildComponent(i),n))return b;return nullptr;}
static bool click(Component& root,const String& n){auto* b=findButton(root,n);if(!b||!b->onClick||!b->isEnabled())return false;b->onClick();return true;}
static float raw(AudioProcessor& p,const char* id){for(auto* par:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id)return q->convertFrom0to1(q->getValue());return -999;}
int main(){ScopedJuceInitialiser_GUI gui;std::unique_ptr<AudioProcessor> p(createPluginFilter());p->prepareToPlay(48000,64);std::unique_ptr<AudioProcessorEditor> e(p->createEditor());e->setVisible(true);if(!selectEnglish(*e))return 90;if(!click(*e,"Presets")||!click(*e,"Load chain"))return 1;if(raw(*p,"eq_enabled")<.5f||std::abs(raw(*p,"eq_hp")-90)>1.f)return 2;MemoryBlock state;p->getStateInformation(state);std::unique_ptr<AudioProcessor> q(createPluginFilter());q->setStateInformation(state.getData(),int(state.getSize()));if(std::abs(raw(*q,"eq_hp")-90)>1.f)return 3;MemoryBlock copy;q->getStateInformation(copy);auto xml=AudioProcessor::getXmlFromBinary(copy.getData(),int(copy.getSize()));if(!xml||xml->getStringAttribute("factoryPresetId")!="LVS-1-1")return 4;e.reset();p->releaseResources();return 0;}
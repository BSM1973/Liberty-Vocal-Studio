#include "LanguageTestHelper.h"
#include "../Source/UI/Language.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <array>
#include <iostream>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
static TextButton* findButton(Component& root,const String& name){
 if(auto* b=dynamic_cast<TextButton*>(&root);b&&b->getButtonText()==name&&b->isVisible())return b;
 for(int i=0;i<root.getNumChildComponents();++i)if(auto* child=root.getChildComponent(i);child&&child->isVisible())if(auto* b=findButton(*child,name))return b;
 return nullptr;
}
static bool click(Component& root,const String& name){if(auto* b=findButton(root,name);b&&b->onClick){b->onClick();return true;}return false;}
static bool validVisibleBounds(Component& root){
 for(int i=0;i<root.getNumChildComponents();++i){auto* child=root.getChildComponent(i);if(!child||!child->isVisible())continue;const auto b=child->getBounds();if(b.isEmpty()||!root.getLocalBounds().contains(b)){std::cerr<<"Invalid visible bounds: "<<child->getName()<<"\n";return false;}}
 return true;
}
static bool capture(Component& editor,const File& folder,const String& name){
 if(!validVisibleBounds(editor))return false;
 auto img=editor.createComponentSnapshot(editor.getLocalBounds(),true,1.f);
 if(!img.isValid()||img.getWidth()!=editor.getWidth()||img.getHeight()!=editor.getHeight())return false;
 auto f=folder.getChildFile(name+".png");f.deleteFile();FileOutputStream stream(f);
 if(!stream.openedOk())return false;
 PNGImageFormat png;return png.writeImageToStream(img,stream);
}
int main(int argc,char** argv){
 if(argc!=2)return 1;
 ScopedJuceInitialiser_GUI init;
 File folder=File::getCurrentWorkingDirectory().getChildFile(String::fromUTF8(argv[1]));if(folder.createDirectory().failed())return 2;
 std::unique_ptr<AudioProcessor> p(createPluginFilter());if(!p)return 3;
 p->prepareToPlay(48000,64);
 std::unique_ptr<AudioProcessorEditor> editor(p->createEditor());if(!editor)return 4;
 editor->setVisible(true);
 auto* language=languageSelector(*editor);if(!language||language->getSelectedId()!=1||language->getText()!=liberty::ui::utf8(u8"Fran\u00e7ais"))return 10;
 for(int lang:{1,2}){
 language->setSelectedId(lang,sendNotificationSync);
 auto tr=[&](const char* s){return liberty::ui::translated(s,lang==1);};
 String prefix=lang==1?"fr-":"en-";
 for(int width:{900,1200,1500,1800}){
  editor->setSize(width,(width*1011+752)/1504);
  if(!click(*editor,tr("Easy"))||!click(*editor,tr("Home"))||!capture(*editor,folder,prefix+"easy-home-"+String(width)))return 5;
  if(!click(*editor,tr("Presets"))||!capture(*editor,folder,prefix+"easy-presets-"+String(width)))return 6;
  if(findButton(*editor,tr("FX Rack"))||findButton(*editor,tr("Vocal Pitch")))return 9;
  if(!click(*editor,tr("Pro")))return 7;
  const std::array<const char*,7> pages{"Home","Presets","FX Rack","Vocal EQ","Space & Width","Settings","Vocal Pitch"};
  for(size_t i=0;i<pages.size();++i)if(!click(*editor,tr(pages[i]))||!capture(*editor,folder,prefix+"pro-"+String(int(i))+"-"+String(width)))return 8;
 }
 }
 MemoryBlock saved;p->getStateInformation(saved);std::unique_ptr<AudioProcessor> restored(createPluginFilter());restored->setStateInformation(saved.getData(),int(saved.getSize()));std::unique_ptr<AudioProcessorEditor> restoredEditor(restored->createEditor());if(!restoredEditor||!languageSelector(*restoredEditor)||languageSelector(*restoredEditor)->getSelectedId()!=2)return 11;
 if(liberty::ui::translated("CLARITY",true)!=String::fromUTF8("CLART\xc3\x89")||liberty::ui::translated("Settings",true)!=String::fromUTF8("R\xc3\xa9glages"))return 12;
 restoredEditor.reset();
 std::cout<<"Native editor captures: 72 (two languages, four widths, nine views)\n";
 editor.reset();p->releaseResources();return 0;
}

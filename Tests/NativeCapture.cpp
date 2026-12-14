#include "LanguageTestHelper.h"
#include "../Source/UI/Language.h"
#include "../Source/UI/RotaryLook.h"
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
static ComboBox* findComboBox(Component& root,const String& id){
 if(auto* box=dynamic_cast<ComboBox*>(&root);box&&box->getComponentID()==id)return box;
 for(int i=0;i<root.getNumChildComponents();++i)if(auto* child=root.getChildComponent(i))if(auto* box=findComboBox(*child,id))return box;
 return nullptr;
}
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
struct ControlCounts{int menus=0,rotaries=0,linear=0,toggles=0,buttons=0;};
static bool styledControls(Component& root,ControlCounts& n){
 if(auto* b=dynamic_cast<ComboBox*>(&root)){
  if(dynamic_cast<liberty::ui::RotaryLook*>(&b->getLookAndFeel())==nullptr)return false;
  ++n.menus;
 }
 if(auto* s=dynamic_cast<Slider*>(&root)){
  if(dynamic_cast<liberty::ui::RotaryLook*>(&s->getLookAndFeel())==nullptr)return false;
  if(s->isRotary())++n.rotaries;else if(s->isHorizontal()||s->isVertical())++n.linear;
 }
 if(auto* b=dynamic_cast<ToggleButton*>(&root)){
  if(dynamic_cast<liberty::ui::RotaryLook*>(&b->getLookAndFeel())==nullptr)return false;
  ++n.toggles;
 }
 if(auto* b=dynamic_cast<TextButton*>(&root)){
  if(dynamic_cast<liberty::ui::RotaryLook*>(&b->getLookAndFeel())==nullptr)return false;
  ++n.buttons;
 }
 for(int i=0;i<root.getNumChildComponents();++i)if(!styledControls(*root.getChildComponent(i),n))return false;
 return true;
}
static bool menuSample(ComboBox& box,const File& folder,const String& name){
 auto* look=dynamic_cast<liberty::ui::ProMenuLook*>(&box.getLookAndFeel());if(!look)return false;
 const int count=box.getNumItems();if(count!=2)return false;
 int w=0,h=0,iw=0,ih=0;
 for(int i=0;i<count;++i){look->getIdealPopupMenuItemSize(box.getItemText(i),false,34,iw,ih);if(ih<34||iw<180)return false;w=jmax(w,iw);h=jmax(h,ih);}
 w=jmax(w,box.getWidth());const int border=look->getPopupMenuBorderSize();
 Image img(Image::ARGB,w+border*2,h*count+border*2,true);Graphics g(img);
 look->drawPopupMenuBackground(g,img.getWidth(),img.getHeight());
 for(int i=0;i<count;++i)look->drawPopupMenuItem(g,{border,border+i*h,w,h},false,true,i==1,box.getSelectedId()==box.getItemId(i),false,box.getItemText(i),{},nullptr,nullptr);
 auto file=folder.getChildFile(name+".png");file.deleteFile();FileOutputStream stream(file);PNGImageFormat png;
 return stream.openedOk()&&png.writeImageToStream(img,stream);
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
 ControlCounts controls;if(!styledControls(*editor,controls)||controls.menus<12||controls.rotaries<29||controls.linear<9||controls.toggles<12||controls.buttons<20)return 13;
 std::cout<<"Shared control look: "<<controls.menus<<" menus, "<<controls.rotaries<<" rotary, "<<controls.linear<<" linear, "<<controls.toggles<<" toggles, "<<controls.buttons<<" buttons\n";
 for(int lang:{1,2}){
 language->setSelectedId(lang,sendNotificationSync);
 auto tr=[&](const char* s){return liberty::ui::translated(s,lang==1);};
 String prefix=lang==1?"fr-":"en-";
 for(int width:{900,1200,1500,1800}){
  editor->setSize(width,(width*1011+752)/1504);
  if(!menuSample(*language,folder,prefix+"menu-render-"+String(width)))return 14;
  if(!click(*editor,tr("Easy"))||!click(*editor,tr("Home"))||!capture(*editor,folder,prefix+"easy-home-"+String(width)))return 5;
  if(!click(*editor,tr("Presets"))||!capture(*editor,folder,prefix+"easy-presets-"+String(width)))return 6;
  if(findButton(*editor,tr("FX Rack"))||findButton(*editor,tr("Vocal Pitch")))return 9;
  if(!click(*editor,tr("Pro")))return 7;
  const std::array<const char*,7> pages{"Home","Presets","FX Rack","Vocal EQ","Space & Width","Settings","Vocal Pitch"};
  for(size_t i=0;i<pages.size();++i)if(!click(*editor,tr(pages[i]))||!capture(*editor,folder,prefix+"pro-"+String(int(i))+"-"+String(width)))return 8;
  if(!click(*editor,tr("Space & Width")))return 15;
  for(const char* effect:{"Doubler","Chorus","Delay","Reverb"})if(!click(*editor,tr(effect))||!capture(*editor,folder,prefix+"space-"+String(effect)+"-"+String(width)))return 16;
 }
 }
 // Capture the active processing status after a live switch to Studio.
 language->setSelectedId(1,sendNotificationSync);
 Thread::sleep(100);Timer::callPendingTimersSynchronously();
 auto* processingMode=findComboBox(*editor,"pitch_studio");if(!processingMode)return 17;
 processingMode->setSelectedId(2,sendNotificationSync);
 Thread::sleep(100);Timer::callPendingTimersSynchronously();
 if(p->getLatencySamples()!=1200)return 18;
 for(int width:{900,1200}){
  editor->setSize(width,(width*1011+752)/1504);
  if(!click(*editor,liberty::ui::translated("Settings",true)))return 19;
  Thread::sleep(100);Timer::callPendingTimersSynchronously();
  if(!capture(*editor,folder,"fr-studio-settings-"+String(width)))return 20;
 }
 std::cout<<"Studio Settings captures: active mode and 25 ms latency at 900/1200 px\n";
 language->setSelectedId(2,sendNotificationSync);
 MemoryBlock saved;p->getStateInformation(saved);std::unique_ptr<AudioProcessor> restored(createPluginFilter());restored->setStateInformation(saved.getData(),int(saved.getSize()));std::unique_ptr<AudioProcessorEditor> restoredEditor(restored->createEditor());if(!restoredEditor||!languageSelector(*restoredEditor)||languageSelector(*restoredEditor)->getSelectedId()!=2)return 11;
 if(liberty::ui::translated("CLARITY",true)!=String::fromUTF8("CLART\xc3\x89")||liberty::ui::translated("Settings",true)!=String::fromUTF8("R\xc3\xa9glages"))return 12;
 restoredEditor.reset();
 std::cout<<"Native editor captures: 104 + 8 popup renderer samples (two languages, four widths)\n";
 editor.reset();p->releaseResources();return 0;
}

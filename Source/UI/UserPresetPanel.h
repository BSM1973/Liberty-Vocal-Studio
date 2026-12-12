#pragma once
#include "VisualPrimitives.h"
#include "../Presets/ProjectUserBank.h"
namespace liberty::ui {
class UserPresetPanel final: public LocalizedPage {
 AudioProcessor& processor;liberty::presets::ProjectUserBank& bank;std::function<void()> recalled;
 TextEditor name;ComboBox saved;TextButton save{"Save user preset"},load{"Load user preset"},remove{"Delete user preset"};TextButton importButton{"Replace bank from file..."},exportButton{"Export bank..."};std::unique_ptr<FileChooser> chooser;std::vector<liberty::presets::ProjectUserBank::Item> rows;String status;
 String selectedId()const{int i=saved.getSelectedItemIndex();return i>=0&&i<int(rows.size())?rows[size_t(i)].first:String();}
 void updateButtons(){load.setEnabled(selectedId().isNotEmpty());remove.setEnabled(selectedId().isNotEmpty());}
 void chooseFile(bool writing){
  if(chooser)return;
  auto initial=File::getSpecialLocation(File::userDocumentsDirectory);
  if(writing)initial=initial.getChildFile("My Vocal Collection.lvbank");
  chooser=std::make_unique<FileChooser>(tr(writing?"Export user preset bank":"Replace all user presets with a validated bank"),initial,"*.lvbank");
  auto safe=Component::SafePointer<UserPresetPanel>(this);
  int flags=FileBrowserComponent::canSelectFiles|(writing?FileBrowserComponent::saveMode|FileBrowserComponent::warnAboutOverwriting:FileBrowserComponent::openMode);
  importButton.setEnabled(false);exportButton.setEnabled(false);
  chooser->launchAsync(flags,[safe,writing](const FileChooser& chosen){
   if(safe==nullptr)return;
   auto path=chosen.getResult();
   if(path!=File()){
    if(writing&&path.getFileExtension().isEmpty())path=path.withFileExtension("lvbank");
    auto result=writing?safe->bank.exportFile(path):safe->bank.importFile(safe->processor,path);
    safe->status=result.wasOk()?(writing?"Bank exported":"User bank replaced; audio settings unchanged"):result.getErrorMessage();
    if(result.wasOk()&&!writing)safe->refresh();
   }
   safe->repaint();
   MessageManager::callAsync([safe]{if(safe!=nullptr){safe->chooser.reset();safe->importButton.setEnabled(true);safe->exportButton.setEnabled(true);}});
  });
 }
public:
 UserPresetPanel(AudioProcessor& p,liberty::presets::ProjectUserBank& b,std::function<void()> fn):processor(p),bank(b),recalled(std::move(fn)){
 name.setTextToShowWhenEmpty("Name your vocal chain",Colour(0xffaaa7bd));name.setInputRestrictions(96);saved.setTextWhenNothingSelected("Choose a saved chain");addAndMakeVisible(name);addAndMakeVisible(saved);addAndMakeVisible(save);addAndMakeVisible(load);addAndMakeVisible(remove);addAndMakeVisible(importButton);addAndMakeVisible(exportButton);importButton.onClick=[this]{chooseFile(false);};exportButton.onClick=[this]{chooseFile(true);};
 saved.onChange=[this]{updateButtons();};save.onClick=[this]{if(bank.save(processor,name.getText())){status="Saved in project";refresh(true);}else status="Enter a valid name; maximum 256 chains";repaint();};
 load.onClick=[this]{if(bank.recall(processor,selectedId())){status="User chain loaded";if(recalled)recalled();}else status="Unable to load chain";repaint();};
 remove.onClick=[this]{if(bank.erase(selectedId())){status="User chain deleted";refresh();if(recalled)recalled();}repaint();};refresh();
 }
 void setFrench(bool value) override{LocalizedPage::setFrench(value);name.setTextToShowWhenEmpty(tr("Name your vocal chain"),Colour(0xffaaa7bd));saved.setTextWhenNothingSelected(tr("Choose a saved chain"));save.setButtonText(tr("Save user preset"));load.setButtonText(tr("Load user preset"));remove.setButtonText(tr("Delete user preset"));importButton.setButtonText(tr("Replace bank from file..."));exportButton.setButtonText(tr("Export bank..."));}
 void refresh(bool newest=false){auto id=selectedId();rows=bank.items();saved.clear(dontSendNotification);int selection=0;for(size_t i=0;i<rows.size();++i){saved.addItem(rows[i].second,int(i)+1);if(rows[i].first==id)selection=int(i)+1;}if(newest&&!rows.empty())selection=int(rows.size());else if(!selection&&!rows.empty())selection=1;saved.setSelectedId(selection,dontSendNotification);updateButtons();repaint();}
 void resized()override{float x=getWidth()/1140.f,y=getHeight()/585.f;auto b=[&](float a,float c,float w,float h){return Rectangle<float>{a*x,c*y,w*x,h*y}.toNearestInt();};name.setBounds(b(24,118,720,45));save.setBounds(b(760,118,350,45));saved.setBounds(b(24,254,1086,48));load.setBounds(b(24,330,530,48));remove.setBounds(b(580,330,530,48));importButton.setBounds(b(24,397,530,48));exportButton.setBounds(b(580,397,530,48));}
 void paint(Graphics& g)override{g.addTransform(AffineTransform::scale(getWidth()/1140.f,getHeight()/585.f));panel(g,{0,0,1140,585},0xff20212e);label(g,"USER PRESET BANK",{24,16,1080,35},23,0xffb58af6,true);label(g,"Save current vocal chain",{24,69,1080,35},19,0xffeeeaf8,true);label(g,tr("Saved chains / ")+String(int(rows.size()))+tr(" of 256"),{24,208,1080,35},19,0xffeeeaf8,true);label(g,status,{24,460,1080,35},17,0xff70e4bd);label(g,"Saved inside this project. Key, scale and latency mode retained.",{24,515,1080,30},16,0xffaaa7bd);}
};
}
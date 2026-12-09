#pragma once
#include "VisualPrimitives.h"
#include "../Presets/PresetQuery.h"
#include "../Presets/LibraryHistory.h"
#include "../Presets/VocalAssistant.h"
#include <functional>
namespace liberty::ui {
class PresetBrowser final : public Component,private ListBoxModel {
 const std::vector<liberty::presets::Chain>& bank;liberty::presets::LibraryHistory& history;ComboBox collection;TextButton star{"Toggle favorite"};TextEditor search;ComboBox genre,role,character,intensity;ListBox list{"Factory chains",this};TextButton load{"Load chain"},clear{"Reset filters"},recommendButton{"Suggest 5 chains"};bool assistantActive=false;std::vector<int> results;int selected=-1,loaded=-1;
 std::function<bool(int)> apply;
 static String str(std::string_view s){return String(s.data(),s.size());}
 static void initBox(ComboBox& b,const String& title){b.addItem(title,1);b.setSelectedId(1,dontSendNotification);b.setColour(ComboBox::backgroundColourId,Colour(0xff191b2b));b.setColour(ComboBox::textColourId,Colour(0xffeeeaf8));}
 void rebuild(){liberty::presets::Filter f;f.search=search.getText().toStdString();if(genre.getSelectedId()>1)f.genre=genre.getText().toStdString().substr(0,genre.getText().toStdString().find(" ("));if(role.getSelectedId()>1)f.role=role.getText().toStdString();if(character.getSelectedId()>1)f.character=character.getText().toStdString();if(intensity.getSelectedId()>1)f.intensity=intensity.getSelectedId()-1;
 results=liberty::presets::find(bank,f);auto h=history.snapshot();if(collection.getSelectedId()==2)results.erase(std::remove_if(results.begin(),results.end(),[&](int i){return std::find(h.favorites.begin(),h.favorites.end(),bank[size_t(i)].id)==h.favorites.end();}),results.end());if(collection.getSelectedId()==3){std::vector<int> ordered;for(auto& id:h.recent)for(int i:results)if(bank[size_t(i)].id==id){ordered.push_back(i);break;}results=std::move(ordered);}if(assistantActive){auto ranked=liberty::presets::recommend(bank,{f.genre,f.role,f.character,f.intensity},bank.size());std::vector<int> ordered;for(auto& m:ranked)if(std::find(results.begin(),results.end(),m.index)!=results.end()){ordered.push_back(m.index);if(ordered.size()==5)break;}results=std::move(ordered);}int previous=selected;list.deselectAllRows();list.updateContent();auto pos=std::find(results.begin(),results.end(),previous);if(pos!=results.end())list.selectRow(int(pos-results.begin()));else if(!results.empty())list.selectRow(0);else {list.deselectAllRows();selected=-1;}load.setEnabled(selected>=0);star.setEnabled(selected>=0);repaint();}
 int getNumRows() override{return int(results.size());}
 void paintListBoxItem(int row,Graphics& g,int w,int h,bool isSelected) override {if(row<0||row>=int(results.size()))return;const auto& p=bank[size_t(results[size_t(row)])];g.fillAll(Colour(isSelected?0xff39304c:row%2?0xff191b29:0xff1d1e2d));g.setColour(Colour(0xffeeeaf8));g.setFont(Font(FontOptions(float(h)*.45f)));g.drawFittedText((isFavorite(p.id)?String::fromUTF8("★ "):String())+str(p.name),8,0,int(w*.59f),h,Justification::centredLeft,1);g.setColour(Colour(0xffaaa7bd));g.setFont(Font(FontOptions(float(h)*.35f)));g.drawFittedText(str(p.genre)+" / "+str(p.role),int(w*.62f),0,int(w*.36f),h,Justification::centredLeft,1);}
 void selectedRowsChanged(int row) override{selected=row>=0&&row<int(results.size())?results[size_t(row)]:-1;load.setEnabled(selected>=0);star.setEnabled(selected>=0);repaint();}
 void listBoxItemDoubleClicked(int,const MouseEvent&) override{loadSelected();}
 void returnKeyPressed(int) override{loadSelected();}
 bool isFavorite(const std::string& id)const{auto h=history.snapshot();return std::find(h.favorites.begin(),h.favorites.end(),id)!=h.favorites.end();}
 void loadSelected(){if(selected>=0&&apply&&apply(selected)){loaded=selected;rebuild();}}
public:
 PresetBrowser(const std::vector<liberty::presets::Chain>& b,liberty::presets::LibraryHistory& h,std::function<bool(int)> fn):bank(b),history(h),apply(std::move(fn)){
 initBox(collection,"Factory");collection.addItem("Starred",2);collection.addItem("Recent",3);addAndMakeVisible(collection);collection.onChange=[this]{rebuild();};addAndMakeVisible(star);star.onClick=[this]{if(selected>=0){history.toggle(bank[size_t(selected)].id);rebuild();}};
 addAndMakeVisible(search);search.setTextToShowWhenEmpty("Search names, genres, roles, characters",Colour(0xffa6a4ba));search.setColour(TextEditor::backgroundColourId,Colour(0xff11131e));search.setColour(TextEditor::textColourId,Colour(0xffeeeaf8));search.onTextChange=[this]{rebuild();};
 initBox(genre,"All genres");for(size_t i=0;i<liberty::presets::profiles.size();++i){auto& p=liberty::presets::profiles[i];genre.addItem(str(p.genre)+" ("+String(p.count)+")",int(i)+2);}
 initBox(role,"All roles");for(auto s:{"Lead","Backing","Ad-lib"})role.addItem(s,role.getNumItems()+1);
 initBox(character,"All characters");for(auto s:{"Balanced","Warm","Clear","Punchy","Spacious"})character.addItem(s,character.getNumItems()+1);
 initBox(intensity,"All intensities");for(int i=1;i<=5;++i)intensity.addItem(String(i),i+1);
 for(auto* box:{&genre,&role,&character,&intensity}){addAndMakeVisible(*box);box->onChange=[this]{rebuild();};}
 list.setColour(ListBox::backgroundColourId,Colour(0xff151624));list.setColour(ListBox::outlineColourId,Colour(0xff333347));list.setOutlineThickness(1);addAndMakeVisible(list);addAndMakeVisible(load);addAndMakeVisible(clear);addAndMakeVisible(recommendButton);recommendButton.onClick=[this]{assistantActive=!assistantActive;recommendButton.setButtonText(assistantActive?"Show all matches":"Suggest 5 chains");rebuild();};
 load.onClick=[this]{loadSelected();};clear.onClick=[this]{assistantActive=false;recommendButton.setButtonText("Suggest 5 chains");search.setText("",false);for(auto* box:{&genre,&role,&character,&intensity})box->setSelectedId(1,dontSendNotification);rebuild();};rebuild();
 }
 ~PresetBrowser() override{list.setModel(nullptr);}
 void setLoaded(int index){if(loaded!=index){loaded=index;rebuild();}}
 void resized() override{float sx=getWidth()/1444.f,sy=getHeight()/662.f;auto b=[&](float x,float y,float w,float h){return Rectangle<float>{x*sx,y*sy,w*sx,h*sy}.toNearestInt();};collection.setBounds(b(14,91,244,36));star.setBounds(b(1088,524,330,38));search.setBounds(b(302,91,736,42));genre.setBounds(b(14,172,244,36));role.setBounds(b(302,166,235,34));character.setBounds(b(549,166,235,34));intensity.setBounds(b(796,166,242,34));clear.setBounds(b(14,220,244,40));recommendButton.setBounds(b(14,350,244,45));list.setBounds(b(302,254,736,390));list.setRowHeight(std::max(20,int(39*sy)));load.setBounds(b(1088,568,330,55));}
 void paint(Graphics& g) override{g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));g.fillAll(Colour(0xff141421));label(g,"SOUND LIBRARY / "+String(int(bank.size()))+" FACTORY CHAINS",{0,0,1000,25},14,0xffb5b1c6,true);label(g,"Factory vocal chains",{0,26,1000,42},34,0xffeeeaf8,true);
 panel(g,{0,73,272,585});panel(g,{288,73,765,585});panel(g,{1069,73,375,585},0xff20212e);label(g,"BROWSE BY GENRE",{15,143,242,25},14,0xffb5b1c6,true);label(g,"16 genres / 200 chains",{15,280,242,25},15,0xffaaa7bd);label(g,"Favorites / recent saved in project",{15,312,242,25},13,0xffaaa7bd);
 const char* labels[]={"Vocal role","Character","Intensity"};for(int i=0;i<3;++i)label(g,labels[i],{302.f+247.f*i,142,235,22},15,0xffaaa7bd,true);panel(g,{288,207,765,38},0xff1c1d2b,0);label(g,String(int(results.size()))+(assistantActive?" SUGGESTIONS / ":" MATCHES / ")+String(int(bank.size())),{303,210,700,31},14,0xffb5b1c6,true);
 label(g,"LOADED CHAIN",{1088,91,330,30},14,0xffb5b1c6,true);label(g,loaded>=0&&loaded<int(bank.size())?str(bank[size_t(loaded)].name):"Studio Starting Point",{1088,125,330,46},23,0xffeeeaf8,true);
 label(g,"SELECTED CHAIN",{1088,205,330,28},14,0xffb58af6,true);if(selected>=0){auto& p=bank[size_t(selected)];label(g,str(p.name),{1088,240,330,46},23,0xffeeeaf8,true);label(g,str(p.genre),{1088,302,330,28},17);label(g,"Role: "+str(p.role),{1088,338,330,28},17);label(g,"Character: "+str(p.character),{1088,374,330,28},17);label(g,"Intensity: "+String(p.intensity)+"/5",{1088,410,330,28},17);label(g,"Key, scale and latency mode retained",{1088,493,330,28},14,0xffaaa7bd);}
 }
};
}
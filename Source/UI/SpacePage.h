#pragma once
#include "VisualPrimitives.h"
#include <atomic>
namespace liberty::ui {
class SpacePage final : public LocalizedPage {
 AudioProcessorValueTreeState& state;std::atomic<float>& delayMeter;std::atomic<float>& reverbMeter;
 int selected=0;std::array<TextButton,4> tabs;std::array<ToggleButton,4> toggles;
 std::array<Slider,13> knobs;std::array<Slider,2> macroKnobs;ComboBox model;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment>,4> toggleLinks;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,13> links;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,2> macroLinks;
 std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment> modelLink;
 const std::array<const char*,4> names{"Doubler","Chorus","Delay","Reverb"};
 const std::array<unsigned,4> colors{0xff70e4bd,0xff8cbcff,0xffb8a0ff,0xffed91d5};
 const std::array<std::vector<const char*>,4> ids{{{"doubler_time","doubler_separation","doubler_mod","doubler_rate","doubler_width","doubler_mix"},{"chorus_rate","chorus_depth","chorus_width","chorus_feedback","chorus_mix"},{"delay_time","delay_feedback","delay_lowcut","delay_highcut","delay_width","delay_duck","delay_mix","delay_duck_threshold","delay_duck_range","delay_duck_attack","delay_duck_release","delay_duck_hold"},{"reverb_predelay","reverb_decay","reverb_size","reverb_diffusion","reverb_damping","reverb_width","reverb_duck","reverb_mix","reverb_duck_threshold","reverb_duck_range","reverb_duck_attack","reverb_duck_release","reverb_duck_hold"}}};
 const std::array<std::vector<const char*>,4> models{{{},{},{"Mono","Stereo","Ping Pong","Slapback","Multi Tap","Filtered Echo"},{"Vocal Room","Studio Chamber","Bright Plate","Dark Plate","Small Hall","Large Hall","Ambience","Vocal Cathedral"}}};
 void select(int i){selected=i;for(int j=0;j<4;++j)tabs[j].setToggleState(i==j,dontSendNotification);modelLink.reset();model.clear(dontSendNotification);model.setVisible(i>=2);if(i>=2){int j=1;for(auto name:models[i])model.addItem(tr(name),j++);modelLink=std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment>(state,i==2?"delay_model":"reverb_model",model);}
 for(auto& l:links)l.reset();for(size_t j=0;j<knobs.size();++j){knobs[j].setVisible(j<ids[i].size());if(j<ids[i].size()){knobs[j].setColour(Slider::rotarySliderFillColourId,Colour(colors[i]));links[j]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(state,ids[i][j],knobs[j]);}}resized();repaint();}
public:
 SpacePage(AudioProcessorValueTreeState& s,std::atomic<float>& d,std::atomic<float>& r):state(s),delayMeter(d),reverbMeter(r){
  const char* enableIds[]={"doubler_enabled","chorus_enabled","delay_enabled","reverb_enabled"};
  for(int i=0;i<4;++i){tabs[i].setButtonText(names[i]);tabs[i].onClick=[this,i]{select(i);};tabs[i].setColour(TextButton::buttonOnColourId,Colour(0xff44335c));addAndMakeVisible(tabs[i]);toggles[i].setButtonText("On");addAndMakeVisible(toggles[i]);toggleLinks[i]=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(state,enableIds[i],toggles[i]);}
  for(auto& k:knobs){k.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(Slider::TextBoxBelow,false,78,20);addChildComponent(k);}
  const char* mi[]={"macro_width","macro_space"};for(int i=0;i<2;++i){macroKnobs[i].setSliderStyle(Slider::RotaryHorizontalVerticalDrag);macroKnobs[i].setTextBoxStyle(Slider::TextBoxBelow,false,68,18);macroKnobs[i].setColour(Slider::rotarySliderFillColourId,Colour(colors[i]));addAndMakeVisible(macroKnobs[i]);macroLinks[i]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(state,mi[i],macroKnobs[i]);}
  addChildComponent(model);select(0);
 }
 void setFrench(bool value) override{LocalizedPage::setFrench(value);for(int i=0;i<4;++i){tabs[i].setButtonText(tr(names[i]));toggles[i].setButtonText(tr("On"));}if(selected>=2)for(size_t i=0;i<models[selected].size();++i)model.changeItemText(int(i)+1,tr(models[selected][i]));}
 void resized() override{float sx=getWidth()/1444.f,sy=getHeight()/662.f;auto b=[&](float x,float y,float w,float h){return Rectangle<float>{x*sx,y*sy,w*sx,h*sy}.toNearestInt();};
  for(int i=0;i<2;++i)macroKnobs[i].setBounds(b(42+i*130,110,100,80));
  for(int i=0;i<4;++i){tabs[i].setBounds(b(28+i*350,213,238,42));toggles[i].setBounds(b(270+i*350,213,91,42));}
  model.setBounds(b(990,272,410,40));for(int j=0;j<13;++j)knobs[j].setBounds(b(37+(j%7)*198,337+(j/7)*135,182,100));
 }
 void paint(Graphics& g) override{g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));panel(g,{0,0,1444,662});label(g,"STEREO FIELD / WET RETURNS",{22,12,900,28},14,0xffb5b1c6,true);label(g,"Space & Width",{22,39,900,40},31,0xffeeeaf8,true);
  panel(g,{22,85,1400,112},0xff202135);label(g,"WIDTH",{42,86,100,24},15,0xff70e4bd,true,Justification::centred);label(g,"SPACE",{172,86,100,24},15,0xff8cbcff,true,Justification::centred);label(g,"Keep the lead centered",{320,105,1070,35},22,0xffeeeaf8,true);label(g,"Parallel wet returns / 0.5 = neutral macro value",{320,145,1070,30},17,0xffaaa7bd);
  panel(g,{22,266,1400,377},0xff181a29);label(g,names[selected],{42,273,550,36},23,colors[selected],true);
  for(size_t j=0;j<ids[selected].size();++j){if(auto* p=state.getParameter(ids[selected][j])){String name=p->getName(80);name=name.fromFirstOccurrenceOf(" ",false,false);label(g,tr(name),{37.f+float(j%7)*198,314.f+float(j/7)*135,182,24},14,0xffeeeaf8,true,Justification::centred);}}
  if(selected>=2){float db=std::clamp((selected==2?delayMeter:reverbMeter).load(),0.f,36.f);label(g,tr("DUCKING  ")+String(db,1)+" dB",{42,609,300,25},15,colors[selected],true);panel(g,{350,615,1040,12},0xff11131d,5);g.setColour(Colour(colors[selected]));g.fillRoundedRectangle(Rectangle<float>{350,615,1040*db/36.f,12},5);}
  else label(g,"Dry lead stays centered; the width macro acts on wet returns.",{42,608,1300,25},15,0xffaaa7bd);
 }
};
}
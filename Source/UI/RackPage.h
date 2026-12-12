#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
class RackPage final : public LocalizedPage {
 int expanded=-1;ComboBox compChoice,satChoice;std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment> compLink,satLink;
 AudioProcessorValueTreeState& state;
 std::array<ToggleButton,5> toggles;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment>,5> toggleLinks;
 std::array<Slider,8> controls;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,8> links;
 const std::array<std::vector<const char*>,5> ids{{{"gate_threshold","gate_range","gate_ratio","gate_attack","gate_release"},{"eq_hp","eq_low","eq_lowmid","eq_mid","eq_highmid","eq_high","eq_air","eq_lp"},{"deesser_frequency","deesser_threshold","deesser_reduction","deesser_release"},{"compressor_threshold","compressor_ratio","compressor_attack","compressor_release","compressor_makeup","compressor_knee"},{"saturation_drive","saturation_mix","saturation_tone","saturation_output"}}};
 void bindControls(){for(auto& link:links)link.reset();for(auto& s:controls)s.setVisible(false);if(expanded<1||expanded>5)return;const auto& group=ids[(size_t)(expanded-1)];for(size_t i=0;i<group.size();++i){auto& s=controls[i];s.setVisible(true);links[i]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(state,group[i],s);}}
 void resized() override {float sx=getWidth()/1444.f,sy=getHeight()/662.f;float pos=91;
  for(int i=0;i<11;++i){if(i>=1&&i<=5)toggles[(size_t)(i-1)].setBounds(Rectangle<float>{1240*sx,pos*sy,165*sx,36*sy}.toNearestInt());if(i==4)compChoice.setBounds(Rectangle<float>{950*sx,pos*sy,228*sx,36*sy}.toNearestInt());if(i==5)satChoice.setBounds(Rectangle<float>{950*sx,pos*sy,228*sx,36*sy}.toNearestInt());pos+=42;if(expanded==i){for(int j=0;j<8;++j)controls[(size_t)j].setBounds(Rectangle<float>{(42.f+j*171.f)*sx,(pos+20)*sy,162*sx,35*sy}.toNearestInt());pos+=64;}}
 }
 const std::array<const char*,11> names{"Input","Gate / Expander","Vocal EQ","De-Esser","Compressor","Saturation","Doubler","Chorus","Delay","Reverb","Output"};
 const std::array<const char*,11> codes{"IN","GATE","EQ","ESS","COMP","SAT","DBL","CH","DLY","REV","OUT"};
 const std::array<unsigned,11> colors{0xff91baf4,0xff85baff,0xff76d9f2,0xffff8fc5,0xffffb578,0xffff8e95,0xff72e6c2,0xff93b8ff,0xffb6a1ff,0xffed91d5,0xff91baf4};
public:
 explicit RackPage(AudioProcessorValueTreeState& s):state(s){
  const char* enabledIds[]={"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled"};
  for(size_t i=0;i<5;++i){toggles[i].setButtonText("On");addAndMakeVisible(toggles[i]);toggleLinks[i]=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(state,enabledIds[i],toggles[i]);}
  const char* cn[]={"Clean Digital","Optical","FET","VCA","Tube","Modern Vocal"};const char* sn[]={"Warm Tube","Tape","Console","Vintage Preamp","Modern Harmonics","Aggressive Drive"};for(int i=0;i<6;++i){compChoice.addItem(cn[i],i+1);satChoice.addItem(sn[i],i+1);}addAndMakeVisible(compChoice);addAndMakeVisible(satChoice);compLink=std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment>(state,"compressor_model",compChoice);satLink=std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment>(state,"saturation_model",satChoice);
  for(auto& c:controls){c.setSliderStyle(Slider::LinearHorizontal);c.setTextBoxStyle(Slider::TextBoxRight,false,54,18);addChildComponent(c);}
 }
 void setFrench(bool value) override{LocalizedPage::setFrench(value);for(auto& t:toggles)t.setButtonText(tr("On"));if(auto* p=dynamic_cast<AudioParameterChoice*>(state.getParameter("compressor_model")))translateItems(compChoice,p->choices,french);if(auto* p=dynamic_cast<AudioParameterChoice*>(state.getParameter("saturation_model")))translateItems(satChoice,p->choices,french);}
 void mouseDown(const MouseEvent& e) override {
  const float y=e.position.y*662.f/getHeight();
  float pos=91;
  for(int i=0;i<11;++i){ if(y>=pos&&y<pos+36){expanded=expanded==i?-1:i;bindControls();resized();repaint();return;} pos+=42+(expanded==i?64:0); }
 }
 void paint(Graphics& g) override {
  g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));
  panel(g,{0,0,1444,662}); label(g,"CHANNEL STRIP / SIGNAL FLOW",{22,12,1000,27},14,0xffb5b1c6,true);
  label(g,"Effects Rack",{22,40,1000,40},31,0xffeeeaf8,true);
  label(g,"FIXED ORDER / INPUT TO OUTPUT",{1100,24,320,30},14,0xffb5b1c6,true);
  float y=91;
  for(int i=0;i<11;++i){
   panel(g,{22,y,1400,36},0xff181a29,8);
   label(g,String(i+1).paddedLeft('0',2),{34,y,30,36},14,0xffaaa7bd,true);
   label(g,codes[(size_t)i],{74,y,60,36},15,colors[(size_t)i],true);
   label(g,names[(size_t)i],{142,y,850,36},18,0xffeeeaf8,true);
   label(g,(expanded==i?"-":"+") ,{1190,y,35,36},22,colors[(size_t)i],true);
   if(i<1||i>5)label(g,(i==0||i==10)?"Gain available":"Space & Width",{1240,y,165,36},15,0xffaaa7bd);
   y+=42;
   if(expanded==i){if(i>=1&&i<=5){const auto& group=ids[(size_t)(i-1)];for(size_t j=0;j<group.size();++j)if(auto* p=state.getParameter(group[j]))label(g,parameterLabel(p->getName(80),french),{42.f+float(j)*171.f,y,162,20},14,0xffb5b1c6);}else label(g,(i==0||i==10)?"Gain is adjustable on Home.":"Edit this processor on Space & Width.",{42,y,1360,50},16,0xffb5b1c6);y+=64;}
  }
 }
};
}
#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
class SpacePage final : public Component {
 int expanded=3;
 AudioProcessorValueTreeState& state;std::atomic<float>& meter;
 static constexpr int active=3;
 std::array<Slider,6> duckControls;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,6> duckLinks;
 ToggleButton enable{"On"};std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> enableLink;
 void updateControls(){for(auto& c:duckControls)c.setVisible(expanded==active);resized();}
 void resized() override {float sx=getWidth()/1444.f,sy=getHeight()/662.f,y=208.f;for(int i=0;i<4;++i){if(i==active)enable.setBounds(Rectangle<float>{1250*sx,y*sy,145*sx,43*sy}.toNearestInt());y+=49;if(expanded==i){if(i==active)for(int j=0;j<6;++j)duckControls[(size_t)j].setBounds(Rectangle<float>{(42.f+j*223.f)*sx,(y+57)*sy,210*sx,62*sy}.toNearestInt());y+=206;}}}
 
 const std::array<const char*,4> names{"Doubler","Chorus","Delay","Reverb"};
 const std::array<unsigned,4> colors{0xff70e4bd,0xff8cbcff,0xffb8a0ff,0xffed91d5};
public:
 SpacePage(AudioProcessorValueTreeState& s,std::atomic<float>& m):state(s),meter(m){
  const char* ids[]={"reverb_duck","reverb_duck_threshold","reverb_duck_range","reverb_duck_attack","reverb_duck_release","reverb_duck_hold"};
  const char* suffix[]={" %"," dB"," dB"," ms"," ms"," ms"};
  for(size_t i=0;i<duckControls.size();++i){auto& c=duckControls[i];c.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);c.setTextBoxStyle(Slider::TextBoxBelow,false,78,18);c.setTextValueSuffix(suffix[i]);addAndMakeVisible(c);duckLinks[i]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(state,ids[i],c);}
  addAndMakeVisible(enable);enableLink=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(state,"reverb_enabled",enable);
 }
 void mouseDown(const MouseEvent& e) override {
  float y=e.position.y*662.f/getHeight(), pos=208;
  for(int i=0;i<4;++i){if(y>=pos&&y<pos+43){expanded=expanded==i?-1:i;updateControls();repaint();return;}pos+=49+(expanded==i?206:0);}
 }
 void paint(Graphics& g) override {
  g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));
  panel(g,{0,0,1444,662});label(g,"STEREO FIELD / WET RETURNS",{22,12,900,28},14,0xffb5b1c6,true);
  label(g,"Space & Width",{22,39,900,40},31,0xffeeeaf8,true);
  panel(g,{22,91,1400,105},0xff202135);
  label(g,"Width",{56,100,100,25},15,0xff70e4bd,true);knob(g,92,153,23,0xff70e4bd);
  label(g,"Space",{176,100,100,25},15,0xffb58af6,true);knob(g,212,153,23,0xffb58af6);
  label(g,"Keep the lead centered",{294,110,1100,36},22,0xffeeeaf8,true);
  label(g,"Stereo layers and wet returns / DSP pending. Macro controls are inactive.",{294,149,1100,30},17,0xffaaa7bd);
  float y=208;
  for(int i=0;i<4;++i){
   panel(g,{22,y,1400,43},0xff181a29,8);label(g,String(i+1).paddedLeft('0',2),{35,y,50,43},14,0xffaaa7bd,true);label(g,names[(size_t)i],{120,y,1000,43},19,colors[(size_t)i],true);
   label(g,expanded==i?"-":"+",{1195,y,35,43},22,colors[(size_t)i],true);if(i!=active)label(g,"DSP pending",{1250,y,150,43},15,0xffaaa7bd);
   y+=49;
   if(expanded==i){
    panel(g,{22,y,1400,198},0xff181a29,8);if(i==active){label(g,"INTELLIGENT DUCKING / WET RETURN",{42,y+9,1000,28},17,colors[(size_t)i],true);
    const char* names[]={"Amount","Threshold","Range","Attack","Release","Hold"};for(int j=0;j<6;++j)label(g,names[j],{42.f+j*223.f,y+33,210,25},16,0xffeeeaf8,true,Justification::centred);
    float db=std::clamp(meter.load(std::memory_order_relaxed),0.f,36.f);label(g,"Reduction  "+String(db,1)+" dB",{42,y+133,350,28},16,0xffb5b1c6,true);panel(g,{395,y+140,980,15},0xff121320,5);g.setColour(Colour(colors[(size_t)i]));g.fillRoundedRectangle(Rectangle<float>{395,y+140,980*db/36.f,15},5.f);
    label(g,"Dry lead preserved / algorithm and other settings in host parameter view",{42,y+163,1300,24},15,0xffaaa7bd);
    }else{
    label(g,"Processor layout preview / inactive",{42,y+9,1300,28},16,0xffaaa7bd);
    const char* reverb[]={"Pre-Delay","Decay","Size","Diffusion","Damping","Low Cut","High Cut","Width","Ducking","Mix"};
    const char* doubler[]={"Width","Separation","Pitch","Time","Modulation","Mix"};
    const char* chorus[]={"Rate","Depth","Width","Feedback","Mix"};
    const char* delay[]={"Time","Feedback","Low Cut","High Cut","Width","Ducking","Mix"};
    const char** controls=i==0?doubler:i==1?chorus:i==2?delay:reverb;const int n=i==0?6:i==1?5:i==2?7:10;
    for(int k=0;k<n;++k){float x=88+k*133.f;label(g,controls[k],{x-60,y+52,120,28},15,0xffeeeaf8,true,Justification::centred);knob(g,x,y+115,26,colors[(size_t)i]);}
    }
    y+=206;
   }
  }
 }
};
}
#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
class SpacePage final : public Component {
 int expanded=3;
 const std::array<const char*,4> names{"Doubler","Chorus","Delay","Reverb"};
 const std::array<unsigned,4> colors{0xff70e4bd,0xff8cbcff,0xffb8a0ff,0xffed91d5};
public:
 void mouseDown(const MouseEvent& e) override {
  float y=e.position.y*662.f/getHeight(), pos=208;
  for(int i=0;i<4;++i){if(y>=pos&&y<pos+43){expanded=expanded==i?-1:i;repaint();return;}pos+=49+(expanded==i?206:0);}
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
   label(g,expanded==i?"-":"+",{1195,y,35,43},22,colors[(size_t)i],true);label(g,"DSP pending",{1250,y,150,43},15,0xffaaa7bd);
   y+=49;
   if(expanded==i){
    panel(g,{22,y,1400,198},0xff181a29,8);label(g,"Processor layout preview / inactive",{42,y+9,1300,28},16,0xffaaa7bd);
    const char* reverb[]={"Pre-Delay","Decay","Size","Diffusion","Damping","Low Cut","High Cut","Width","Ducking","Mix"};
    const char* doubler[]={"Width","Separation","Pitch","Time","Modulation","Mix"};
    const char* chorus[]={"Rate","Depth","Width","Feedback","Mix"};
    const char* delay[]={"Time","Feedback","Low Cut","High Cut","Width","Ducking","Mix"};
    const char** controls=i==0?doubler:i==1?chorus:i==2?delay:reverb;const int n=i==0?6:i==1?5:i==2?7:10;
    for(int k=0;k<n;++k){float x=88+k*133.f;label(g,controls[k],{x-60,y+52,120,28},15,0xffeeeaf8,true,Justification::centred);knob(g,x,y+115,26,colors[(size_t)i]);}
    y+=206;
   }
  }
 }
};
}
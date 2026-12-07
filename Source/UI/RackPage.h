#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
class RackPage final : public Component {
 int expanded=-1;
 const std::array<const char*,11> names{"Input","Gate / Expander","Vocal EQ","De-Esser","Compressor","Saturation","Doubler","Chorus","Delay","Reverb","Output"};
 const std::array<const char*,11> codes{"IN","GATE","EQ","ESS","COMP","SAT","DBL","CH","DLY","REV","OUT"};
 const std::array<unsigned,11> colors{0xff91baf4,0xff85baff,0xff76d9f2,0xffff8fc5,0xffffb578,0xffff8e95,0xff72e6c2,0xff93b8ff,0xffb6a1ff,0xffed91d5,0xff91baf4};
public:
 void mouseDown(const MouseEvent& e) override {
  const float y=e.position.y*662.f/getHeight();
  float pos=91;
  for(int i=0;i<11;++i){ if(y>=pos&&y<pos+36){expanded=expanded==i?-1:i;repaint();return;} pos+=42+(expanded==i?64:0); }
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
   label(g,(i==0||i==10)?"Gain available":"DSP pending",{1240,y,165,36},15,0xffaaa7bd);
   y+=42;
   if(expanded==i){label(g,(i==0||i==10)?"Gain is adjustable on Home in the foundation editor.":"Processor controls will be enabled once its DSP engine is implemented.",{42,y,1360,50},16,0xffb5b1c6);y+=64;}
  }
 }
};
}
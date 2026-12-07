#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
class PresetBrowser final : public Component {
 TextEditor search;
public:
 PresetBrowser() {
  addAndMakeVisible(search); search.setTextToShowWhenEmpty("Search sounds, genres, or effects",Colour(0xffa6a4ba));
  search.setColour(TextEditor::backgroundColourId,Colour(0xff11131e)); search.setColour(TextEditor::textColourId,Colour(0xffeeeaf8));
  search.onTextChange=[this]{ repaint(); };
 }
 void resized() override { const float x=getWidth()/1444.f,y=getHeight()/662.f; search.setBounds(Rectangle<float>{302*x,91*y,736*x,42*y}.toNearestInt()); }
 void paint(Graphics& g) override {
  g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));
  g.fillAll(Colour(0xff141421));
  label(g,"SOUND LIBRARY / 0 FACTORY CHAINS",{0,0,1000,25},14,0xffb5b1c6,true);
  label(g,"All factory chains",{0,26,1000,42},34,0xffeeeaf8,true);
  panel(g,{0,73,272,585}); panel(g,{288,73,765,585}); panel(g,{1069,73,375,585},0xff20212e);
  panel(g,{12,85,248,44},0xff11131e,8);panel(g,{16,90,62,34},0xff282b3c,5);label(g,"Factory",{20,91,58,32},16,0xffeeeaf8,true);label(g,"Starred   Recent   User",{82,91,173,32},16,0xffb5b1c6);
  label(g,"BROWSE BY GENRE",{15,143,242,25},14,0xffb5b1c6,true);
  panel(g,{12,172,248,35},0xff282b3c,5); label(g,"All Genres                         0",{22,174,230,31},16);
  const char* filters[]={"Vocal type","Vocal role","Character","Intensity"};for(int i=0;i<4;++i){const float x=302.f+185.f*i;label(g,filters[i],{x,142,178,22},15,0xffaaa7bd,true);panel(g,{x,166,178,28},0xff1b1b2b,5);label(g,"Unavailable",{x+8,167,160,26},14,0xff8c899e);}
  panel(g,{288,207,765,38},0xff1c1d2b,0); label(g,"0 CHAINS / 0",{303,210,700,31},14,0xffb5b1c6,true);
  label(g,search.getText().isEmpty()?"No factory chains installed.":"No chains match this search.",{308,270,710,35},19,0xffeeeaf8,true);
  label(g,"Factory bank will be implemented in a later DSP phase.",{308,310,710,32},16,0xffaaa7bd);
  label(g,"LOADED CHAIN",{1088,91,330,30},14,0xffb5b1c6,true);
  label(g,"Studio Starting Point",{1088,143,330,47},27,0xffeeeaf8,true);
  label(g,"Foundation: input and output gain only.",{1088,192,330,38},15,0xffaaa7bd);
 }
};
}
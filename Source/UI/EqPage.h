#pragma once
#include "VisualPrimitives.h"
#include <cmath>
namespace liberty::ui {
class EqPage final : public Component {
 int band=2;std::array<float,1025> spectrum{};double rate=48000.;bool hasSpectrum=false;
 const std::array<const char*,8> names{"High pass","Low shelf","Low mid","Mid","High mid","High shelf","Air band","Low pass"};
 const std::array<float,8> freq{75,160,340,950,3000,7600,11500,20000};
 const std::array<unsigned,8> colors{0xff70dde2,0xff61e4be,0xffffb779,0xfff1d88b,0xfff18ab8,0xffb69af9,0xff9aaeff,0xff8fc8e3};
public:
 void updateSpectrum(const float* magnitudes,double sr){rate=sr;for(size_t i=0;i<spectrum.size();++i)spectrum[i]=magnitudes[i]/512.f;hasSpectrum=true;repaint();}
 void mouseDown(const MouseEvent& e) override {
  const float x=e.position.x*1444.f/getWidth(), y=e.position.y*662.f/getHeight();
  if(y>=495&&y<=554){band=jlimit(0,7,int(x/180.5f));repaint();}
 }
 void paint(Graphics& g) override {
  g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));
  panel(g,{0,0,1444,662}); label(g,"TONE LAB / 03",{22,10,900,23},14,0xffb58af6,true);
  label(g,"Vocal EQ",{22,32,220,43},34,0xffeeeaf8,true);label(g,"Eight bands / minimum phase / live output spectrum",{250,39,900,30},16,0xffaaa7bd);
  panel(g,{22,83,1400,397},0xff11131d);
  const float left=80,right=1375,top=105,bottom=445;
  auto px=[&](float f){return left+(right-left)*std::log(f/20.f)/std::log(1000.f);};
  for(float f: {20.f,50.f,100.f,200.f,500.f,1000.f,2000.f,5000.f,10000.f,20000.f}){float x=px(f);g.setColour(Colour(0xff292b39));g.drawVerticalLine(int(x),top,bottom);label(g,f>=1000.f?String(f/1000.f, f==1000.f?0:0)+"k":String(int(f)),{x-30,bottom+4,60,22},12,0xffa7a5bc,false,Justification::centred);}
  for(int i=0;i<=9;++i){float y=top+(bottom-top)*i/9.f;g.setColour(Colour(0xff292b39));g.drawHorizontalLine(int(y),left,right);label(g,String(24-i*6),{33,y-10,43,20},13,0xffaaa7bd);}
  float zero=top+(bottom-top)*4.f/9.f;g.setColour(Colour(0xff777487));g.drawLine(left,zero,right,zero,1.f);
  if(hasSpectrum){Path line;bool started=false;for(int bin=1;bin<=1024;++bin){float hz=float(bin*rate/2048.);if(hz<20||hz>20000)continue;float d=Decibels::gainToDecibels(spectrum[(size_t)bin],-90.f);float x=px(hz),y=top+(bottom-top)*jlimit(0.f,1.f,-d/90.f);if(!started){line.startNewSubPath(x,y);started=true;}else line.lineTo(x,y);}g.setColour(Colour(0xff76d9f2).withAlpha(.8f));g.strokePath(line,PathStrokeType(1.5f));}
  for(int i=0;i<8;++i){float x=px(freq[(size_t)i]);g.setColour(Colour(colors[(size_t)i]).withAlpha(i==band?1.f:.55f));g.drawEllipse(x-12,zero-12,24,24,2);label(g,String(i+1),{x-12,zero-12,24,24},13,colors[(size_t)i],true,Justification::centred);}
  for(int i=0;i<8;++i){float x=7+180.f*i;panel(g,{x,495,172,55},i==band?0xff322b30:0xff191b29,7);label(g,names[(size_t)i],{x+8,498,156,25},15,colors[(size_t)i],true);label(g,String(freq[(size_t)i],0)+" Hz",{x+8,522,156,23},14,0xffaaa7bd);}
  label(g,"Selected band: "+String(names[(size_t)band])+" / Reference frequency",{22,565,1000,34},17,0xffeeeaf8,true);
  label(g,"Live output spectrum (channel 1). EQ controls in FX Rack; response curve pending.",{22,605,1370,32},16,0xffaaa7bd);
 }
};
}
#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
class RotaryLook final : public LookAndFeel_V4 {
public:
 void drawButtonBackground(Graphics& g,Button& button,const Colour&,bool hovered,bool down) override {
  const bool tab=button.getHeight()>button.getWidth()/3&&button.getButtonText()!="Easy"&&button.getButtonText()!="Pro";
  auto r=button.getLocalBounds().toFloat();
  if(tab){if(button.getToggleState()||hovered){g.setGradientFill(ColourGradient(Colour(0xff191827),0.f,0.f,Colour(0xff302644),0.f,r.getBottom(),false));g.fillRect(r);}if(button.getToggleState()){g.setColour(Colour(0xffb58af6));g.fillRect(r.getX()+8.f,r.getBottom()-3.f,r.getWidth()-16.f,2.f);}}
  else {g.setColour(Colour(button.getToggleState()?0xff302644:0xff131420));g.fillRoundedRectangle(r.reduced(1.f),6.f);g.setColour(Colour(button.getToggleState()?0xff685187:0xff343447));g.drawRoundedRectangle(r.reduced(1.f),6.f,1.f);}
  if(down){g.setColour(Colours::white.withAlpha(.06f));g.fillRoundedRectangle(r,4.f);}
 }
 Font getTextButtonFont(TextButton& button,int h) override {return Font(FontOptions(jlimit(11.f,19.f,float(h)*.31f),Font::bold));}
 void drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider& slider) override {
  auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(5.f);float radius=jmin(r.getWidth(),r.getHeight())*.46f;
  auto c=r.getCentre();const auto accent=slider.findColour(Slider::rotarySliderFillColourId);float angle=start+(end-start)*pos;
  Path track;track.addCentredArc(c.x,c.y,radius,radius,0.f,start,end,true);g.setColour(Colour(0xff303245));g.strokePath(track,PathStrokeType(3.2f,PathStrokeType::curved,PathStrokeType::rounded));
  Path arc;arc.addCentredArc(c.x,c.y,radius,radius,0.f,start,angle,true);g.setColour(accent);g.strokePath(arc,PathStrokeType(3.2f,PathStrokeType::curved,PathStrokeType::rounded));
  auto face=Rectangle<float>(radius*1.65f,radius*1.65f).withCentre(c);
  g.setGradientFill(ColourGradient(Colour(0xff242637),face.getCentreX(),face.getY(),Colour(0xff141624),face.getCentreX(),face.getBottom(),false));g.fillEllipse(face);
  g.setColour(Colour(0xff393b4e));g.drawEllipse(face,1.f);
  auto p1=c.getPointOnCircumference(radius*.58f,angle);auto p2=c.getPointOnCircumference(radius*.79f,angle);g.setColour(accent);g.drawLine(Line<float>(p1,p2),2.f);
 }
};
}
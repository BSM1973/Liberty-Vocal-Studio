#pragma once
#include "ProMenuLook.h"
namespace liberty::ui {
class RotaryLook final : public ProMenuLook {
public:
 void drawRotarySlider(Graphics& g,int x,int y,int w,int h,float pos,float start,float end,Slider& slider) override {
  auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(jlimit(2.f,6.f,float(jmin(w,h))*.06f));float radius=jmin(r.getWidth(),r.getHeight())*.46f;
  if(radius<2.f)return;
  const float stroke=jlimit(1.4f,4.2f,radius*.082f);
  auto c=r.getCentre();const auto accent=slider.findColour(Slider::rotarySliderFillColourId).withMultipliedAlpha(slider.isEnabled()?1.f:.45f);float angle=start+(end-start)*pos;
  Path track;track.addCentredArc(c.x,c.y,radius,radius,0.f,start,end,true);g.setColour(Colour(0xff303245));g.strokePath(track,PathStrokeType(stroke,PathStrokeType::curved,PathStrokeType::rounded));
  Path arc;arc.addCentredArc(c.x,c.y,radius,radius,0.f,start,angle,true);g.setColour(accent);g.strokePath(arc,PathStrokeType(stroke,PathStrokeType::curved,PathStrokeType::rounded));
  auto face=Rectangle<float>(radius*1.65f,radius*1.65f).withCentre(c);
  g.setGradientFill(ColourGradient(Colour(0xff242637),face.getCentreX(),face.getY(),Colour(0xff141624),face.getCentreX(),face.getBottom(),false));g.fillEllipse(face);
  g.setColour(Colour(0xff393b4e));g.drawEllipse(face,1.f);
  auto p1=c.getPointOnCircumference(radius*.58f,angle);auto p2=c.getPointOnCircumference(radius*.79f,angle);g.setColour(accent);g.drawLine(Line<float>(p1,p2),jlimit(1.f,2.7f,radius*.052f));
 }
 void drawLinearSlider(Graphics& g,int x,int y,int w,int h,float pos,float minPos,float maxPos,Slider::SliderStyle style,Slider& slider) override{
  if(style!=Slider::LinearHorizontal&&style!=Slider::LinearVertical){
   ProMenuLook::drawLinearSlider(g,x,y,w,h,pos,minPos,maxPos,style,slider);return;
  }
  if(w<=0||h<=0)return;
  const bool horizontal=style==Slider::LinearHorizontal;
  const float cx=float(x)+float(w)*.5f,cy=float(y)+float(h)*.5f;
  const float thickness=jlimit(3.f,6.f,float(horizontal?h:w)*.23f);
  const float lo=float(horizontal?x:y),hi=lo+float(horizontal?w:h),p=jlimit(lo,hi,pos);
  const auto tint=slider.findColour(Slider::trackColourId).withMultipliedAlpha(slider.isEnabled()?1.f:.45f);
  auto track=horizontal?Rectangle<float>(lo,cy-thickness*.5f,hi-lo,thickness):Rectangle<float>(cx-thickness*.5f,lo,thickness,hi-lo);
  g.setColour(Colour(0xff303245));g.fillRoundedRectangle(track,thickness*.5f);
  auto fill=horizontal?Rectangle<float>(lo,track.getY(),p-lo,thickness):Rectangle<float>(track.getX(),p,thickness,hi-p);
  g.setColour(tint);if(!fill.isEmpty())g.fillRoundedRectangle(fill,thickness*.5f);
  const float radius=jlimit(3.f,7.f,float(horizontal?h:w)*.24f);
  const Point<float> c=horizontal?Point<float>(p,cy):Point<float>(cx,p);
  auto thumb=Rectangle<float>(radius*2.f,radius*2.f).withCentre(c);
  g.setGradientFill(ColourGradient(Colour(0xff36364a),c.x,thumb.getY(),Colour(0xff171825),c.x,thumb.getBottom(),false));g.fillEllipse(thumb);
  g.setColour(tint);g.drawEllipse(thumb,1.5f);
 }

};
}
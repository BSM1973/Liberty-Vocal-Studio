#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include "Language.h"
namespace liberty::ui {
using namespace juce;
inline void panel(Graphics& g,Rectangle<float> r,unsigned c=0xff1a1b29,float radius=12) {
 g.setColour(Colour(c)); g.fillRoundedRectangle(r,radius); g.setColour(Colour(0xff333347)); g.drawRoundedRectangle(r.reduced(.5f),radius,1);
}
inline void label(Graphics& g,const String& s,Rectangle<float> r,float size=16,unsigned c=0xffeeeaf8,bool bold=false,Justification align=Justification::centredLeft) {
 g.setColour(Colour(c)); g.setFont(Font(FontOptions(size,bold?Font::bold:Font::plain))); g.drawFittedText(s,r.toNearestInt(),align,1);
}
class LocalizedPage : public Component {
protected:
 bool french=true;
 String tr(const String& s)const{return translated(s,french);}
 void label(Graphics& g,const String& s,Rectangle<float> r,float size=16,unsigned c=0xffeeeaf8,bool bold=false,Justification align=Justification::centredLeft){liberty::ui::label(g,tr(s),r,size,c,bold,align);}
public:
 virtual void setFrench(bool value){french=value;repaint();}
};
inline void knob(Graphics& g,float x,float y,float radius,unsigned c) {
 g.setColour(Colour(0xff292b3d)); g.drawEllipse(x-radius,y-radius,2*radius,2*radius,4);
 g.setGradientFill(ColourGradient(Colour(0xff222437),x,y-radius,Colour(0xff141624),x,y+radius,false)); g.fillEllipse(x-radius+7,y-radius+7,2*radius-14,2*radius-14);g.setColour(Colour(0xff35374b));g.drawEllipse(x-radius+7,y-radius+7,2*radius-14,2*radius-14,1);
 Path arc; arc.addCentredArc(x,y,radius,radius,0.f,3.9f,6.2831853f,true);
 g.setColour(Colour(c).withAlpha(.78f)); g.strokePath(arc,PathStrokeType(3.8f,PathStrokeType::curved,PathStrokeType::rounded));g.drawLine(x,y-radius*.72f,x,y-radius*.49f,2.4f);
}
}

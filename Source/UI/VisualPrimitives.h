#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
namespace liberty::ui {
using namespace juce;
inline void panel(Graphics& g,Rectangle<float> r,unsigned c=0xff1a1b29,float radius=12) {
 g.setColour(Colour(c)); g.fillRoundedRectangle(r,radius); g.setColour(Colour(0xff333347)); g.drawRoundedRectangle(r.reduced(.5f),radius,1);
}
inline void label(Graphics& g,const String& s,Rectangle<float> r,float size=16,unsigned c=0xffeeeaf8,bool bold=false,Justification align=Justification::centredLeft) {
 g.setColour(Colour(c)); g.setFont(Font(FontOptions(size,bold?Font::bold:Font::plain))); g.drawFittedText(s,r.toNearestInt(),align,1);
}
inline void knob(Graphics& g,float x,float y,float radius,unsigned c) {
 g.setColour(Colour(0xff292b3d)); g.drawEllipse(x-radius,y-radius,2*radius,2*radius,3);
 g.setColour(Colour(0xff141624)); g.fillEllipse(x-radius+7,y-radius+7,2*radius-14,2*radius-14);
 Path arc; arc.addCentredArc(x,y,radius,radius,0.f,3.8f,5.6f,true);
 g.setColour(Colour(c).withAlpha(.45f)); g.strokePath(arc,PathStrokeType(3.f,PathStrokeType::curved,PathStrokeType::rounded));
}
}

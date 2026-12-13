#pragma once
#include "VisualPrimitives.h"
#include "Layout.h"
#include <functional>
namespace liberty::ui {
class SettingsPage final : public LocalizedPage {
 std::array<TextButton,3> sizesButtons;
 int activeLatency=0; double activeRate=48000.;bool selectedStudio=false,activeStudio=false;
 TextButton reset{"Reset input / output gain"},levelMatch{"Vocal Level Match"};
public:
 std::function<void(int)> onSize;
 std::function<void()> onReset;
 SettingsPage(){
  const char* labels[]={"75%","100%","125%"};
  for(size_t i=0;i<3;++i){auto& b=sizesButtons[i]; b.setButtonText(labels[i]);b.setColour(TextButton::buttonColourId,Colour(0xff242338));b.setColour(TextButton::buttonOnColourId,Colour(0xff554075)); b.onClick=[this,i]{if(onSize)onSize(sizes[i]);};addAndMakeVisible(b);}
  reset.onClick=[this]{if(onReset)onReset();};addAndMakeVisible(reset);
  levelMatch.setClickingTogglesState(true);addAndMakeVisible(levelMatch);
 }
 TextButton& levelMatchButton(){return levelMatch;}
 void setFrench(bool value) override{LocalizedPage::setFrench(value);reset.setButtonText(tr("Reset input / output gain"));levelMatch.setButtonText(tr("Vocal Level Match"));}
 void resized() override{
  const float x=getWidth()/1444.f,y=getHeight()/662.f;
  for(size_t i=0;i<3;++i)sizesButtons[i].setBounds(Rectangle<float>{(750.f+78.f*float(i))*x,226*y,74*x,43*y}.toNearestInt());
  reset.setBounds(Rectangle<float>{40*x,520*y,320*x,42*y}.toNearestInt());
  levelMatch.setBounds(Rectangle<float>{40*x,310*y,320*x,42*y}.toNearestInt());
  selectWidth(int(getWidth()*1504.f/1444.f));
 }
 void refreshProcessing(int samples,double rate,bool selected,bool active){if(activeLatency!=samples||activeRate!=rate||selectedStudio!=selected||activeStudio!=active){activeLatency=samples;activeRate=rate;selectedStudio=selected;activeStudio=active;repaint();}}
 void selectWidth(int width){int best=0;for(int i=1;i<3;++i)if(std::abs(width-sizes[(size_t)i])<std::abs(width-sizes[(size_t)best]))best=i;for(int i=0;i<3;++i)sizesButtons[(size_t)i].setToggleState(i==best,dontSendNotification);}
 void paint(Graphics& g) override{
  g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));
  panel(g,{0,0,1444,662});label(g,"WORKSTATION PREFERENCES",{22,12,1000,27},14,0xffb5b1c6,true);label(g,"Settings",{22,40,1000,40},31,0xffeeeaf8,true);
  label(g,"LIBERTY MUSIC SOFTWARE",{1160,25,270,30},14,0xffb5b1c6,true);
  panel(g,{22,99,692,326},0xff1a1b2e);panel(g,{729,99,693,326},0xff1a1b2e);
  label(g,"Processing mode",{40,114,650,34},22,0xffeeeaf8,true);
  panel(g,{40,156,135,38},0xff2e2544,7);label(g,activeStudio?"Studio":"Record",{50,158,115,34},17,0xffeeeaf8,true);if(selectedStudio!=activeStudio)label(g,"Switching mode...",{195,158,460,34},16,0xffb58af6);
  label(g,"Record: analysis. Studio: pitch correction and optional formants.",{40,211,650,32},16,0xffaaa7bd);
  label(g,tr("Reported latency: ")+String(activeLatency)+tr(" samples")+" / "+String(1000.*activeLatency/std::max(1.,activeRate),2)+" ms",{40,258,650,35},19,0xff80e8c2,true);
  label(g,"Level matching / sample peak protection",{40,363,650,32},16,0xffaaa7bd);
  label(g,"Editor & metering",{750,114,650,34},22,0xffeeeaf8,true);
  label(g,"Input / output peak and compressor reduction metering.",{750,155,650,32},16,0xffaaa7bd);
  label(g,"Interface size (100% = 1200 x 807)",{750,194,650,30},17);
  label(g,"Aspect ratio is preserved on resize.",{750,282,650,30},16,0xffaaa7bd);
  panel(g,{22,440,692,200},0xff1a1b2e);panel(g,{729,440,693,200},0xff1a1b2e);
  label(g,"Project starting point",{40,455,650,34},22,0xffeeeaf8,true);label(g,"Reset input and output gain to 0 dB; other settings are retained.",{40,492,650,26},16,0xffaaa7bd);
  label(g,"About Vocal Studio",{750,455,650,34},22,0xffeeeaf8,true);label(g,"One Plugin. 200 Vocal Chains. Find Your Sound.",{750,492,650,30},17,0xffaaa7bd);
  label(g,"200 factory chains / 16 genres / user banks",{750,535,650,32},16,0xffb58af6,true);
 }
};
}
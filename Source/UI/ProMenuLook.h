#pragma once
#include "VisualPrimitives.h"
namespace liberty::ui {
// Instance-owned styling. Never change JUCE's global LookAndFeel in a plugin.
class ProMenuLook : public LookAndFeel_V4 {
 static Colour accent(){return Colour(0xffb99af9);}
 static Colour ink(){return Colour(0xfff0edf8);}
 static Colour muted(){return Colour(0xffa9a5bd);}
 static void chevron(Graphics& g,Point<float> c,bool up=false,bool right=false){
  Path p;
  if(right){p.startNewSubPath(c.x-2.f,c.y-4.f);p.lineTo(c.x+2.f,c.y);p.lineTo(c.x-2.f,c.y+4.f);}
  else {const float d=up?-1.f:1.f;p.startNewSubPath(c.x-4.f,c.y-2.f*d);p.lineTo(c.x,c.y+2.f*d);p.lineTo(c.x+4.f,c.y-2.f*d);}
  g.strokePath(p,PathStrokeType(1.7f,PathStrokeType::curved,PathStrokeType::rounded));
 }
public:
 ProMenuLook(){
  setColour(ComboBox::backgroundColourId,Colour(0xff202132));
  setColour(ComboBox::textColourId,ink());
  setColour(ComboBox::outlineColourId,Colour(0xff414056));
  setColour(ComboBox::arrowColourId,accent());
  setColour(PopupMenu::backgroundColourId,Colour(0xff181925));
  setColour(PopupMenu::textColourId,ink());
  setColour(PopupMenu::highlightedBackgroundColourId,Colour(0xff38304b));
  setColour(PopupMenu::highlightedTextColourId,ink());
  setColour(PopupMenu::headerTextColourId,muted());
  setColour(TextButton::textColourOffId,ink());
  setColour(TextButton::textColourOnId,ink());
  setColour(ToggleButton::textColourId,ink());
  setColour(Slider::rotarySliderFillColourId,accent());
  setColour(Slider::trackColourId,accent());
  setColour(Slider::backgroundColourId,Colour(0xff303245));
  setColour(Slider::thumbColourId,accent());
  setColour(Slider::textBoxTextColourId,ink());
  setColour(Slider::textBoxBackgroundColourId,Colour(0xff191b29));
  setColour(Slider::textBoxOutlineColourId,Colour(0xff414056));
  setColour(Slider::textBoxHighlightColourId,Colour(0xff584675));

 }
 Font getComboBoxFont(ComboBox& b) override{
  return Font(FontOptions(jlimit(11.f,17.f,float(b.getHeight())*.43f),Font::plain));
 }
 void positionComboBoxText(ComboBox& b,Label& l) override{
  const int arrow=jlimit(22,34,b.getHeight()), inset=jlimit(6,12,b.getHeight()/4);
  l.setBounds(inset,1,jmax(1,b.getWidth()-arrow-inset-5),jmax(1,b.getHeight()-2));
  l.setFont(getComboBoxFont(b));l.setJustificationType(Justification::centredLeft);
  l.setBorderSize(BorderSize<int>(0));l.setMinimumHorizontalScale(.85f);
 }
 void drawComboBox(Graphics& g,int w,int h,bool down,int,int,int,int,ComboBox& box) override{
  auto r=Rectangle<float>(0.f,0.f,float(w),float(h)).reduced(1.f);
  const float radius=jlimit(4.f,9.f,float(h)*.23f);
  const bool active=down||box.isPopupActive(),hover=box.isMouseOver(true),focus=box.hasKeyboardFocus(true);
  const float opacity=box.isEnabled()?1.f:.46f;
  auto top=Colour(active?0xff39304b:hover?0xff2b293e:0xff252638);
  auto bottom=Colour(active?0xff2a243b:0xff1a1b29);
  g.setGradientFill(ColourGradient(top.withMultipliedAlpha(opacity),0.f,r.getY(),bottom.withMultipliedAlpha(opacity),0.f,r.getBottom(),false));
  g.fillRoundedRectangle(r,radius);
  g.setColour((active||focus?accent():hover?Colour(0xff77708f):Colour(0xff414056)).withMultipliedAlpha(opacity));
  g.drawRoundedRectangle(r,radius,active||focus?1.5f:1.f);
  const float arrow=float(jlimit(22,34,h)), x=r.getRight()-arrow;
  g.setColour(Colour(0xff454257).withMultipliedAlpha(.7f*opacity));
  g.drawVerticalLine(int(x),r.getY()+5.f,r.getBottom()-5.f);
  g.setColour(accent().withMultipliedAlpha(opacity));chevron(g,{x+arrow*.5f,r.getCentreY()},active);
 }
 PopupMenu::Options getOptionsForComboBoxPopupMenu(ComboBox& b,Label& l) override{
  return LookAndFeel_V4::getOptionsForComboBoxPopupMenu(b,l)
    .withMinimumWidth(jmax(180,b.getWidth())).withMaximumNumColumns(1).withStandardItemHeight(34);
 }
 Font getPopupMenuFont() override{return Font(FontOptions(15.f,Font::plain));}
 int getPopupMenuBorderSize() override{return 6;}
 void getIdealPopupMenuItemSize(const String& text,bool separator,int standard,int& w,int& h) override{
  h=separator?12:jmax(34,standard);
  w=separator?64:jmax(180,int(std::ceil(getPopupMenuFont().getStringWidthFloat(text)))+76);
 }
 void drawPopupMenuBackground(Graphics& g,int w,int h) override{
  g.fillAll(Colour(0xff181925));
  auto r=Rectangle<float>(0.f,0.f,float(w),float(h)).reduced(.75f);
  g.setGradientFill(ColourGradient(Colour(0xff232436),0.f,0.f,Colour(0xff171824),0.f,float(h),false));g.fillRoundedRectangle(r,8.f);
  g.setColour(Colour(0xff53506a));g.drawRoundedRectangle(r,8.f,1.f);
 }
 void drawPopupMenuItem(Graphics& g,const Rectangle<int>& area,bool separator,bool active,bool highlighted,bool ticked,bool submenu,const String& text,const String& shortcut,const Drawable* icon,const Colour* overrideColour) override{
  auto row=area.toFloat().reduced(3.f,2.f);
  if(separator){g.setColour(Colour(0xff3d3b50));g.drawHorizontalLine(area.getCentreY(),row.getX()+10.f,row.getRight()-10.f);return;}
  if(active&&(highlighted||ticked)){
   g.setColour(Colour(highlighted?0xff403551:0xff2d283e));g.fillRoundedRectangle(row,6.f);
   g.setColour(accent().withAlpha(highlighted?.95f:.6f));g.fillRoundedRectangle(row.getX()+1.f,row.getY()+5.f,2.5f,jmax(1.f,row.getHeight()-10.f),1.2f);
  }
  auto content=row.reduced(10.f,0.f);
  auto mark=content.removeFromLeft(22.f);
  const float alpha=active?1.f:.42f;
  if(ticked){
   const auto c=mark.getCentre();g.setColour(accent().withMultipliedAlpha(alpha));
   Path check;check.startNewSubPath(c.x-5.f,c.y);check.lineTo(c.x-1.f,c.y+4.f);check.lineTo(c.x+6.f,c.y-4.f);
   g.strokePath(check,PathStrokeType(2.f,PathStrokeType::curved,PathStrokeType::rounded));
  }else if(icon!=nullptr){icon->drawWithin(g,mark.reduced(3.f,4.f),RectanglePlacement::centred,alpha);}
  if(submenu){auto right=content.removeFromRight(18.f);g.setColour(muted().withMultipliedAlpha(alpha));chevron(g,right.getCentre(),false,true);}
  if(shortcut.isNotEmpty()){
   auto key=content.removeFromRight(jmin(content.getWidth()*.36f,90.f));g.setFont(Font(FontOptions(12.f)));
   g.setColour(muted().withMultipliedAlpha(alpha));g.drawFittedText(shortcut,key.toNearestInt(),Justification::centredRight,1);
  }
  g.setFont(getPopupMenuFont());g.setColour((overrideColour?*overrideColour:ink()).withMultipliedAlpha(alpha));
  g.drawFittedText(text,content.toNearestInt(),Justification::centredLeft,1,.85f);
 }
 void drawPopupMenuSectionHeader(Graphics& g,const Rectangle<int>& area,const String& s) override{
  g.setFont(Font(FontOptions(12.f,Font::bold)));g.setColour(accent());g.drawFittedText(s,area.reduced(14,2),Justification::centredLeft,1);
 }
 void drawButtonBackground(Graphics& g,Button& b,const Colour&,bool hovered,bool down) override{
  auto r=b.getLocalBounds().toFloat().reduced(1.f);
  if(r.isEmpty())return;
  const bool selected=b.getToggleState(), nav=b.getComponentID().startsWith("nav-");
  const float alpha=b.isEnabled()?1.f:.46f;
  const float radius=jlimit(4.f,9.f,r.getHeight()*.20f);
  const auto top=Colour(selected?0xff3d3154:hovered?0xff2c2b40:0xff242536);
  const auto bottom=Colour(selected?0xff2b243e:0xff191a28);
  g.setGradientFill(ColourGradient(top.withMultipliedAlpha(alpha),0.f,r.getY(),bottom.withMultipliedAlpha(alpha),0.f,r.getBottom(),false));g.fillRoundedRectangle(r,radius);
  g.setColour((b.hasKeyboardFocus(true)?accent():Colour(selected?0xff78609c:0xff3e3d52)).withMultipliedAlpha(alpha));
  g.drawRoundedRectangle(r,radius,selected?1.3f:1.f);
  if(selected&&r.getWidth()>24.f){
   g.setColour(accent().withMultipliedAlpha(alpha));
   if(nav)g.fillRoundedRectangle(r.getX()+8.f,r.getBottom()-3.f,r.getWidth()-16.f,2.f,1.f);
   else g.fillRoundedRectangle(r.getX()+5.f,r.getY()+5.f,2.f,jmax(1.f,r.getHeight()-10.f),1.f);
  }
  if(down){g.setColour(Colours::white.withAlpha(.06f*alpha));g.fillRoundedRectangle(r,radius);}
 }
 Font getTextButtonFont(TextButton&,int h) override{return Font(FontOptions(jlimit(10.f,17.f,float(h)*.38f),Font::bold));}
 void drawButtonText(Graphics& g,TextButton& b,bool,bool down) override{
  auto r=b.getLocalBounds().reduced(jlimit(4,9,b.getHeight()/5),2);
  if(r.isEmpty())return;
  if(down)r.translate(0,1);
  g.setFont(getTextButtonFont(b,b.getHeight()));
  g.setColour(ink().withAlpha(b.isEnabled()?(b.getToggleState()?1.f:.90f):.45f));
  g.drawFittedText(b.getButtonText(),r,Justification::centred,1,.75f);
 }
 void drawToggleButton(Graphics& g,ToggleButton& b,bool hovered,bool down) override{
  drawButtonBackground(g,b,Colours::transparentBlack,hovered,down);
  auto r=b.getLocalBounds().toFloat().reduced(5.f,3.f);
  if(r.isEmpty())return;
  const float alpha=b.isEnabled()?1.f:.45f;
  const bool on=b.getToggleState();
  const float h=jlimit(9.f,17.f,r.getHeight()*.60f),w=h*1.72f;
  auto t=r.removeFromLeft(w+3.f);
  auto pill=Rectangle<float>(w,h).withCentre({t.getX()+w*.5f,t.getCentreY()});
  g.setColour(Colour(on?0xff67518d:0xff333547).withMultipliedAlpha(alpha));g.fillRoundedRectangle(pill,h*.5f);
  g.setColour((on?accent():muted()).withMultipliedAlpha(alpha));g.drawRoundedRectangle(pill,h*.5f,1.f);
  const float d=h-5.f;
  const float cx=on?pill.getRight()-h*.5f:pill.getX()+h*.5f;
  g.fillEllipse(Rectangle<float>(d,d).withCentre({cx,pill.getCentreY()}));
  g.setColour(ink().withMultipliedAlpha(alpha));g.setFont(Font(FontOptions(jlimit(9.f,15.f,r.getHeight()*.53f),Font::bold)));
  if(!r.isEmpty())g.drawFittedText(b.getButtonText(),r.toNearestInt(),Justification::centredLeft,1,.75f);
 }

};
// Walk descendants because the browser contains a nested user-bank panel.
inline void attachProMenus(Component& c,ProMenuLook* look){
 if(auto* box=dynamic_cast<ComboBox*>(&c)){if(look==nullptr)box->hidePopup();box->setLookAndFeel(look);}
 else if(auto* button=dynamic_cast<Button*>(&c))button->setLookAndFeel(look);
 else if(auto* slider=dynamic_cast<Slider*>(&c))slider->setLookAndFeel(look);
 for(int i=0;i<c.getNumChildComponents();++i)if(auto* child=c.getChildComponent(i))attachProMenus(*child,look);
}
}

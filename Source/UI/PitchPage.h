#pragma once
#include "VisualPrimitives.h"
#include "../DSP/PitchScale.h"
#include <atomic>
namespace liberty::ui {
class PitchPage final: public LocalizedPage {
 AudioProcessorValueTreeState& state;std::atomic<float>& hz;std::atomic<float>& confidence;std::atomic<float>& cents;std::atomic<int>& target;std::atomic<int>& range;std::atomic<int>& held;
 std::array<ComboBox,4> choices;std::array<Slider,4> knobs;ToggleButton analyze{"Pitch analysis"},midi{"MIDI target"};std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> midiLink;std::array<std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment>,4> choiceLinks;std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,4> knobLinks;std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> analysisLink;
 std::array<float,160> history{};size_t head=0;int latency=0;bool studio=false;
public:
 PitchPage(AudioProcessorValueTreeState& s,std::atomic<float>& h,std::atomic<float>& c,std::atomic<float>& d,std::atomic<int>& t,std::atomic<int>& r,std::atomic<int>& m):state(s),hz(h),confidence(c),cents(d),target(t),range(r),held(m){
  const char* ids[]={"pitch_root","pitch_scale","pitch_mode","pitch_studio"};for(int i=0;i<4;++i){auto* p=dynamic_cast<AudioParameterChoice*>(state.getParameter(ids[i]));if(p)choices[i].addItemList(p->choices,1);choices[i].setComponentID(ids[i]);addAndMakeVisible(choices[i]);choiceLinks[i]=std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment>(state,ids[i],choices[i]);}
  const char* f[]={"pitch_speed","pitch_amount","pitch_humanize","pitch_tuning"};const char* suffix[]={" ms"," %"," %"," Hz"};for(int i=0;i<4;++i){knobs[i].setSliderStyle(Slider::RotaryHorizontalVerticalDrag);knobs[i].setTextBoxStyle(Slider::TextBoxBelow,false,80,20);knobs[i].setTextValueSuffix(suffix[i]);knobs[i].setColour(Slider::rotarySliderFillColourId,Colour(0xffb58af6));addAndMakeVisible(knobs[i]);knobLinks[i]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(state,f[i],knobs[i]);}
  midi.setComponentID("pitch_midi_target");addAndMakeVisible(midi);midiLink=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(state,"pitch_midi_target",midi);addAndMakeVisible(analyze);analysisLink=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(state,"pitch_analysis_enabled",analyze);
 }
 void setFrench(bool value) override{LocalizedPage::setFrench(value);analyze.setButtonText(tr("Pitch analysis"));midi.setButtonText(tr("MIDI target"));const char* ids[]={"pitch_root","pitch_scale","pitch_mode","pitch_studio"};for(int i=0;i<4;++i)if(auto* p=dynamic_cast<AudioParameterChoice*>(state.getParameter(ids[i])))translateItems(choices[i],p->choices,french);}
 void refresh(int samples,bool active){latency=samples;studio=active;float f=hz.load();history[head]=f>0?liberty::pitch::midi(f):0;head=(head+1)%history.size();repaint();}
 void resized() override {float x=getWidth()/1444.f,y=getHeight()/662.f;auto b=[&](float a,float c,float w,float h){return Rectangle<float>{a*x,c*y,w*x,h*y}.toNearestInt();};for(int i=0;i<4;++i){choices[i].setBounds(b(42+i*340,106,310,38));knobs[i].setBounds(b(42+i*340,476,310,110));}analyze.setBounds(b(1060,36,180,36));midi.setBounds(b(1245,36,175,36));}
 void paint(Graphics& g) override{g.addTransform(AffineTransform::scale(getWidth()/1444.f,getHeight()/662.f));panel(g,{0,0,1444,662});label(g,"VOCAL PITCH / REALTIME CONTROL",{22,12,1000,25},14,0xffb58af6,true);label(g,"Vocal Pitch",{22,39,900,42},31,0xffeeeaf8,true);
 const char* labels[]={"KEY","SCALE","CHARACTER","PROCESSING MODE"};for(int i=0;i<4;++i)label(g,labels[i],{42.f+i*340,82,310,24},15,0xffb5b1c6,true);
 panel(g,{22,160,1400,275},0xff11131d);float f=hz.load();label(g,f>0?String(f,1)+" Hz":"Unvoiced",{42,168,300,30},21,0xff70d9f0,true);label(g,tr("Confidence ")+String(confidence.load()*100,0)+"%",{350,168,260,30},16,0xffaaa7bd);label(g,tr("Target MIDI ")+(held.load()>=0?String(held.load()):target.load()>=0?String(target.load()):String("--")),{620,168,260,30},16,0xff70e4bd,true);label(g,"Correction "+String(cents.load(),1)+" ct",{900,168,300,30},16,0xffb58af6,true);
 const float left=70,right=1390,top=213,bottom=411;for(int i=0;i<=6;++i){float y=top+(bottom-top)*i/6;g.setColour(Colour(0xff303246));g.drawHorizontalLine(int(y),left,right);label(g,String(96-i*12),{26,y-10,42,20},12,0xffaaa7bd);}
 Path trace;bool started=false;for(size_t i=0;i<history.size();++i){float m=history[(head+i)%history.size()];if(m<=0){started=false;continue;}float x=left+(right-left)*float(i)/float(history.size()-1),y=top+(bottom-top)*jlimit(0.f,1.f,(96-m)/72.f);if(!started){trace.startNewSubPath(x,y);started=true;}else trace.lineTo(x,y);}g.setColour(Colour(0xffb58af6));g.strokePath(trace,PathStrokeType(2.f));
 const char* k[]={"RETUNE SPEED","AMOUNT","HUMANIZE","TUNING"};for(int i=0;i<4;++i)label(g,k[i],{42.f+i*340,451,310,25},15,0xffeeeaf8,true,Justification::centred);
 const char* ranges[]={"Unknown","Low","Middle","High"};label(g,tr("F0 range: ")+tr(ranges[jlimit(0,3,range.load())])+tr("  | Active latency: ")+String(latency)+tr(" samples"),{42,595,1340,24},16,0xff70e4bd,true);label(g,studio?"Studio: pitch correction and MIDI target.":"Record: analysis and MIDI monitoring only. Select Studio for correction.",{42,624,1340,24},15,0xffaaa7bd);
 }
};
}
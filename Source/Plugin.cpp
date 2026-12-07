#include <juce_audio_utils/juce_audio_utils.h>
#include "Gain.h"
#include "DSP/compressor.h"
#include "UI/Layout.h"
#include "UI/RotaryLook.h"
#include "UI/SettingsPage.h"
#include "UI/PresetBrowser.h"
#include "UI/RackPage.h"
#include "UI/EqPage.h"
#include "UI/SpacePage.h"
#include <atomic>
#include <algorithm>
using namespace juce;

class VocalProcessor final : public AudioProcessor {
public:
 AudioProcessorValueTreeState state{*this,nullptr,"VocalStudio",makeLayout()};
 std::atomic<float> inputPeak{0}, outputPeak{0};
 VocalProcessor(): AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)) {
  inParam=state.getRawParameterValue("input"); outParam=state.getRawParameterValue("output"); enabled=state.getRawParameterValue("compressor_enabled"); model=state.getRawParameterValue("compressor_model"); dspParams[0]=state.getRawParameterValue("compressor_threshold"); dspParams[1]=state.getRawParameterValue("compressor_ratio"); dspParams[2]=state.getRawParameterValue("compressor_attack"); dspParams[3]=state.getRawParameterValue("compressor_release"); dspParams[4]=state.getRawParameterValue("compressor_makeup"); dspParams[5]=state.getRawParameterValue("compressor_knee"); setLatencySamples(0);
 }
 static AudioProcessorValueTreeState::ParameterLayout makeLayout() {
  AudioProcessorValueTreeState::ParameterLayout p;
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"input",1},"Input Gain",NormalisableRange<float>{-24.f,24.f,.1f},0.f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"output",1},"Output Gain",NormalisableRange<float>{-24.f,24.f,.1f},0.f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"compressor_enabled",1},"VOCAL COMPRESSOR QA Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_threshold",1},"compressor Threshold dB",NormalisableRange<float>{-60.0f,0.0f,1.0f},-20.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_ratio",1},"compressor Ratio",NormalisableRange<float>{1.0f,20.0f,0.1f},4.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_attack",1},"compressor Attack ms",NormalisableRange<float>{0.1f,100.0f,0.1f},5.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_release",1},"compressor Release ms",NormalisableRange<float>{5.0f,500.0f,1.0f},80.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_makeup",1},"compressor Makeup dB",NormalisableRange<float>{-12.0f,18.0f,0.1f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_knee",1},"compressor Knee dB",NormalisableRange<float>{0.0f,18.0f,0.1f},6.0f));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"compressor_model",1},"Compressor Character",StringArray{"Clean Digital","Optical character","FET character","VCA character","Tube character","Modern Vocal"},0));
  return p;
 }
 const String getName() const override { return "LIBERTY VOCAL STUDIO"; }
 bool acceptsMidi() const override { return false; }
 bool producesMidi() const override { return false; }
 bool isMidiEffect() const override { return false; }
 double getTailLengthSeconds() const override { return 0; }
 int getNumPrograms() override { return 1; }
 int getCurrentProgram() override { return 0; }
 void setCurrentProgram(int) override {}
 const String getProgramName(int) override { return {}; }
 void changeProgramName(int,const String&) override {}
 bool isBusesLayoutSupported(const BusesLayout& l) const override {
  const auto in=l.getMainInputChannelSet(), out=l.getMainOutputChannelSet();
  return in==out && (in==AudioChannelSet::mono() || in==AudioChannelSet::stereo());
 }
 void prepareToPlay(double sr,int) override {
  kernel.prepare(sr);wet.reset(sr,.02);wet.setCurrentAndTargetValue(enabled->load());
  inGain.reset(sr,.015); outGain.reset(sr,.015);
  inGain.setCurrentAndTargetValue(liberty::dbToGain(inParam->load()));
  outGain.setCurrentAndTargetValue(liberty::dbToGain(outParam->load()));
  inputPeak.store(0); outputPeak.store(0); setLatencySamples(0);
 }
 void releaseResources() override {}
 void processBlock(AudioBuffer<float>& b,MidiBuffer&) override {
  ScopedNoDenormals noDenormals;
  for(int c=getTotalNumInputChannels();c<b.getNumChannels();++c) b.clear(c,0,b.getNumSamples());
  inGain.setTargetValue(liberty::dbToGain(inParam->load()));
  outGain.setTargetValue(liberty::dbToGain(outParam->load()));
  std::array<float,6> values{};for(size_t k=0;k<values.size();++k)values[k]=dspParams[k]->load(std::memory_order_relaxed);kernel.setModel(int(model->load(std::memory_order_relaxed)));kernel.configure(values.data());wet.setTargetValue(enabled->load(std::memory_order_relaxed));
  float ip=0.f,op=0.f;
  for(int i=0;i<b.getNumSamples();++i) {
   const float a=inGain.getNextValue(), z=outGain.getNextValue();
   const int n=std::min(2,b.getNumChannels());float dry[2]{},frame[2]{};for(int c=0;c<n;++c){dry[c]=frame[c]=b.getSample(c,i)*a;ip=std::max(ip,std::abs(dry[c]));}
   kernel.process(frame,n);const float w=wet.getNextValue();
   for(int c=0;c<n;++c){const float y=liberty::applyGain(dry[c]+w*(frame[c]-dry[c]),z);b.setSample(c,i,y);op=std::max(op,std::abs(y));}
  }
  inputPeak.store(ip,std::memory_order_relaxed); outputPeak.store(op,std::memory_order_relaxed);
 }
 bool hasEditor() const override { return true; }
 AudioProcessorEditor* createEditor() override;
 void getStateInformation(MemoryBlock& b) override { if(auto xml=state.copyState().createXml()) copyXmlToBinary(*xml,b); }
 void setStateInformation(const void* d,int n) override { if(auto xml=getXmlFromBinary(d,n)) if(xml->hasTagName(state.state.getType())) state.replaceState(ValueTree::fromXml(*xml)); }
private:
 std::atomic<float>* inParam=nullptr; std::atomic<float>* outParam=nullptr;
 SmoothedValue<float> inGain,outGain,wet;
 liberty::dsp::Kernel kernel;
 std::atomic<float>* enabled=nullptr;std::atomic<float>* model=nullptr;
 std::array<std::atomic<float>*,6> dspParams{};
};

class VocalEditor final : public AudioProcessorEditor,private Timer {
public:
 explicit VocalEditor(VocalProcessor& p):AudioProcessorEditor(p),proc(p) {
  setup(input,Colour(0xff70d9f0)); setup(output,Colour(0xfff69ac6)); addAndMakeVisible(input); addAndMakeVisible(output);
  a=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"input",input);
  b=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"output",output);
  input.setLookAndFeel(&rotary);output.setLookAndFeel(&rotary);
  const char* names[]={"Home","Presets","FX Rack","Vocal EQ","Space & Width","Settings"};
  for(int i=0;i<6;++i){auto& tab=nav[(size_t)i];tab.setButtonText(names[i]);style(tab);tab.setLookAndFeel(&rotary);tab.onClick=[this,i]{setPage(i);};addAndMakeVisible(tab);}
  easy.setButtonText("Easy");pro.setButtonText("Pro");style(easy);style(pro);easy.setLookAndFeel(&rotary);pro.setLookAndFeel(&rotary);addAndMakeVisible(easy);addAndMakeVisible(pro);
  easy.onClick=[this]{setMode(false);};pro.onClick=[this]{setMode(true);};
  addChildComponent(presets);addChildComponent(rack);addChildComponent(eq);addChildComponent(space);addChildComponent(settings);
  settings.onSize=[this](int w){setSize(w,liberty::ui::heightFor(w));};
  settings.onReset=[this]{resetGains();};
  setResizable(true,true);setResizeLimits(900,liberty::ui::heightFor(900),1800,liberty::ui::heightFor(1800));if(auto* c=getConstrainer())c->setFixedAspectRatio(1504.0/1011.0);setSize(1200,liberty::ui::heightFor(1200));setMode(false);startTimerHz(30);
 }
 ~VocalEditor() override {input.setLookAndFeel(nullptr);output.setLookAndFeel(nullptr);for(auto& t:nav)t.setLookAndFeel(nullptr);easy.setLookAndFeel(nullptr);pro.setLookAndFeel(nullptr);}
 void resized() override {
  auto s=getLocalBounds().toFloat();
  const float sx=s.getWidth()/1504.f, sy=s.getHeight()/1011.f;
  auto bounds=[&](liberty::ui::Bounds b){return Rectangle<float>{b.x*sx,b.y*sy,b.w*sx,b.h*sy}.toNearestInt();};
  input.setBounds(bounds(liberty::ui::inputKnob));output.setBounds(bounds(liberty::ui::outputKnob));
  for(size_t i=0;i<nav.size();++i)nav[i].setBounds(bounds(liberty::ui::tabs[i]));
  easy.setBounds(bounds({1276,30,62,38}));pro.setBounds(bounds({1342,30,58,38}));
  for(Component* p:pages())p->setBounds(bounds(liberty::ui::body));
  settings.selectWidth(getWidth());
 }
 void paint(Graphics& real) override {
  real.saveState(); real.addTransform(AffineTransform::scale(getWidth()/1504.f,getHeight()/1011.f)); auto& g=real;
  g.fillAll(Colour(0xff13131f));g.setGradientFill(ColourGradient(Colour(0xff12131e),0.f,800.f,Colour(0xff211d31),1504.f,0.f,false));g.fillRect(0,0,1504,1011);
  panel(g,{0,0,1504,99},0xff1b192a,0);g.setGradientFill(ColourGradient(Colour(0xff14141f),0.f,50.f,Colour(0xff211d32),1504.f,50.f,false));g.fillRect(1,1,1502,97);
  text(g,"LIBERTY MUSIC SOFTWARE",{106,17,700,25},14,0xffb7b2c9,true);
  text(g,"LIBERTY VOCAL STUDIO",{106,40,850,42},35,0xfff2ecff,true);
  Path logo; for(int i=0;i<6;++i){float a=MathConstants<float>::pi/3.f*i-MathConstants<float>::halfPi;float x=58+28*std::cos(a),y=50+28*std::sin(a);if(i==0)logo.startNewSubPath(x,y);else logo.lineTo(x,y);}logo.closeSubPath();g.setColour(Colour(0xffb58af6));g.strokePath(logo,PathStrokeType(2.f));Path wave;wave.startNewSubPath(40,55);wave.lineTo(47,55);wave.lineTo(52,39);wave.lineTo(59,64);wave.lineTo(65,35);wave.lineTo(70,55);wave.lineTo(76,55);g.strokePath(wave,PathStrokeType(2.f));
  text(g,"ONE PLUGIN / 200 VOCAL CHAINS TARGET",{950,25,318,40},14,0xffb7b2c9,true);
  panel(g,{0,100,1504,66},0xff171724,0);
  text(g,"VOCAL MULTI-EFFECTS",{1235,111,240,45},15,0xff82e8c5,true);
  auto tab=liberty::ui::tabs[(size_t)currentPage];g.setColour(Colour(0xffb68aff));g.fillRect(tab.x+10,162,tab.w-20,3);
  panel(g,{26,182,1444,85},0xff232238,14);
  panel(g,{148,194,proMode?759.f:926.f,60},0xff131420,10);
  g.setColour(Colour(0xff645081));g.drawRoundedRectangle(Rectangle<float>{148,194,proMode?759.f:926.f,60},10.f,1.3f);
  panel(g,{161,205,42,38},0xff29243e,8);g.setColour(Colour(0xffb58af6));for(int i=0;i<5;++i){const float h=8.f+float((i*7)%17);g.drawLine(169.f+i*6.f,224.f-h*.5f,169.f+i*6.f,224.f+h*.5f,2.f);}
  text(g,"STARTING POINT",{217,199,650,20},13,0xffb58af6,true);
  text(g,"Studio Starting Point",{217,218,650,30},25,0xfff3efff,true);
  text(g,"Single starting point",{42,206,96,44},13,0xffaaa7bd,false);
  if(proMode)text(g,"A/B pending",{925,206,148,44},15,0xffaaa7bd,false);
  text(g,"PROCESSING MODE",{1085,191,230,25},13,0xffb7b2c9,true);
  panel(g,{1085,216,91,31},0xff302644,6);text(g,"Record",{1097,217,78,29},16,0xfff3efff,true);
  text(g,"Studio pending",{1182,217,132,29},14,0xffaaa7bd,false);
  text(g,"REPORTED LATENCY",{1322,191,142,24},12,0xffb7b2c9,true);
  text(g,String(proc.getLatencySamples())+" samples",{1322,214,142,22},17,0xff82e8c5,true);text(g,"0.00 ms (core)",{1322,235,142,19},12,0xffaaa7bd,false);
  if(currentPage==0){
  panel(g,{26,281,1048,662},0xff1a1b2a,15);
  text(g,"01   PERFORMANCE SURFACE",{48,299,970,22},14,0xffb8b3cb,true);
  text(g,"Vocal Macros",{48,321,980,42},30,0xfff2effa,true);
  const char* names[]={"BODY","CLARITY","PRESENCE","DYNAMICS","COLOR","AIR","WIDTH","SPACE"};
  const unsigned colors[]={0xffb58af6,0xff73d9f2,0xfff77db8,0xffffa46e,0xffb29aff,0xff6ed8ef,0xff70e4b7,0xffef92d5};
  for(int i=0;i<8;++i) {
   const float x=48.f+253.f*(i%4), y=370.f+278.f*(i/4);
   panel(g,{x,y,242,263},0xff1d1e30,12);g.setGradientFill(ColourGradient(Colour(0xff232439),x,y,Colour(0xff191b2a),x+242,y+263,false));g.fillRoundedRectangle(Rectangle<float>{x+1,y+1,240,261},11.f);
   const char* description[]={"Fullness & warmth","Definition & focus","Front-of-mix energy","Level & punch","Harmonic character","High-frequency detail","Stereo layers","Wet returns"};
   liberty::ui::knob(g,x+121,y+87,51,colors[i]);
   centered(g,names[i],{x,y+146,242,35},20,0xfff2effa);
   centered(g,description[i],{x,y+183,242,24},16,0xffb7b2c9);
   centered(g,"DSP pending",{x,y+215,242,22},14,colors[i]);
  }
  panel(g,{1090,281,380,662},0xff191a28,15);
  text(g,"02   SIGNAL MONITOR",{1112,299,340,22},14,0xffb8b3cb,true);
  text(g,"Input / Output",{1112,321,340,42},30,0xfff2effa,true);
  meter(g,"Input Peak",proc.inputPeak.load(),390);
  meter(g,"Output Peak",proc.outputPeak.load(),448);text(g,"Comp Reduction / DSP pending",{1112,507,340,26},15,0xffaaa7bd,false);g.setColour(Colour(0xff303446));for(int i=0;i<20;++i)g.fillRect(1112.f+i*16.8f,537.f,14.f,10.f);
  text(g,"INPUT GAIN",{1150,685,140,35},15,0xff70d9f0,true);
  text(g,"OUTPUT GAIN",{1300,685,140,35},15,0xfff69ac6,true);
  }
  panel(g,{0,958,1504,53},0xff11131e,0);
  text(g,"LIBERTY MUSIC SOFTWARE",{26,959,350,49},14,0xffb8b3cb,true); centered(g,"One Plugin. 200 Vocal Chains. Find Your Sound.",{370,959,764,49},15,0xffb8b3cb); text(g,"VOCAL STUDIO / QA",{1280,959,220,49},14,0xffb8b3cb,true);
  real.restoreState();
 }
private:
 VocalProcessor& proc;
 liberty::ui::RotaryLook rotary;
 std::array<TextButton,6> nav;
 TextButton easy,pro;
 liberty::ui::PresetBrowser presets;
 liberty::ui::RackPage rack;
 liberty::ui::EqPage eq;
 liberty::ui::SpacePage space;
 liberty::ui::SettingsPage settings;
 int currentPage=0;
 bool proMode=false;
 std::array<Component*,5> pages(){return {&presets,&rack,&eq,&space,&settings};}
 static void style(TextButton& b){b.setColour(TextButton::buttonColourId,Colour(0xff191827));b.setColour(TextButton::buttonOnColourId,Colour(0xff302644));b.setColour(TextButton::textColourOffId,Colour(0xffb7b2c9));b.setColour(TextButton::textColourOnId,Colour(0xfff2ecff));}
 void setMode(bool enabled){proMode=enabled;easy.setToggleState(!enabled,dontSendNotification);pro.setToggleState(enabled,dontSendNotification);for(size_t i=0;i<nav.size();++i)nav[i].setVisible(enabled||i<2);setPage(currentPage);}
 void setPage(int selected){currentPage=liberty::ui::pageForMode(selected,proMode);for(size_t i=0;i<nav.size();++i)nav[i].setToggleState(int(i)==currentPage,dontSendNotification);auto p=pages();for(size_t i=0;i<p.size();++i)p[i]->setVisible(currentPage==int(i+1));input.setVisible(currentPage==0);output.setVisible(currentPage==0);repaint();}
 void resetGains(){for(const char* id:{"input","output"})if(auto* p=proc.state.getParameter(id)){p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(0.f));p->endChangeGesture();}}
 Slider input,output;
 std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> a,b;
 void timerCallback() override { if(currentPage==0)repaint(); }
 static void setup(Slider& s,Colour c) {
  s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag); s.setTextBoxStyle(Slider::TextBoxBelow,false,80,20);
  s.setColour(Slider::rotarySliderFillColourId,c); s.setColour(Slider::textBoxTextColourId,c);
  s.setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack); s.setTextValueSuffix(" dB");
  s.setDoubleClickReturnValue(true,0.0);
 }
 void panel(Graphics& g,Rectangle<float> r,unsigned c,float radius) {
  g.setColour(Colour(c)); g.fillRoundedRectangle(r,radius); g.setColour(Colour(0xff333347)); g.drawRoundedRectangle(r.reduced(.5f),radius,1);
 }
 static void text(Graphics& g,const String& s,Rectangle<float> r,float size,unsigned c,bool bold) {
  g.setColour(Colour(c)); g.setFont(Font(FontOptions(size,bold?Font::bold:Font::plain))); g.drawFittedText(s,r.toNearestInt(),Justification::centredLeft,1);
 }
 static void centered(Graphics& g,const String& s,Rectangle<float> r,float size,unsigned c) {
  g.setColour(Colour(c)); g.setFont(Font(FontOptions(size,Font::bold))); g.drawFittedText(s,r.toNearestInt(),Justification::centred,1);
 }
 void meter(Graphics& g,const String& name,float value,float y) {
  auto db=Decibels::gainToDecibels(value,-60.f); text(g,name,{1112,y,185,26},16,0xfff2effa,true);
  text(g,String(db,1)+" dB",{1340,y,108,26},15,0xffb8b3cb,false);
  for(int i=0;i<20;++i) { g.setColour(Colour(i < jlimit(0,20,int((db+60.f)/60.f*20.f)) ? (i>=18?0xfff9a768:0xff7be5bc):0xff303446)); g.fillRect(1112.f+i*16.8f,y+31,14.f,10.f); }
 }
};
AudioProcessorEditor* VocalProcessor::createEditor(){ return new VocalEditor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new VocalProcessor(); }

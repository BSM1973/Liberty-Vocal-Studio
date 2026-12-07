#include <juce_audio_utils/juce_audio_utils.h>
#include "Gain.h"
#include <atomic>
#include <algorithm>
using namespace juce;

class VocalProcessor final : public AudioProcessor {
public:
 AudioProcessorValueTreeState state{*this,nullptr,"VocalStudio",makeLayout()};
 std::atomic<float> inputPeak{0}, outputPeak{0};
 VocalProcessor(): AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)) {
  inParam=state.getRawParameterValue("input"); outParam=state.getRawParameterValue("output"); setLatencySamples(0);
 }
 static AudioProcessorValueTreeState::ParameterLayout makeLayout() {
  AudioProcessorValueTreeState::ParameterLayout p;
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"input",1},"Input Gain",NormalisableRange<float>{-24.f,24.f,.1f},0.f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"output",1},"Output Gain",NormalisableRange<float>{-24.f,24.f,.1f},0.f));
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
  float ip=0.f,op=0.f;
  for(int i=0;i<b.getNumSamples();++i) {
   const float a=inGain.getNextValue(), z=outGain.getNextValue();
   for(int c=0;c<b.getNumChannels();++c) {
    auto* data=b.getWritePointer(c);
    const float x=data[i]*a;
    ip=std::max(ip,std::abs(x));
    data[i]=liberty::applyGain(x,z);
    op=std::max(op,std::abs(data[i]));
   }
  }
  inputPeak.store(ip,std::memory_order_relaxed); outputPeak.store(op,std::memory_order_relaxed);
 }
 bool hasEditor() const override { return true; }
 AudioProcessorEditor* createEditor() override;
 void getStateInformation(MemoryBlock& b) override { if(auto xml=state.copyState().createXml()) copyXmlToBinary(*xml,b); }
 void setStateInformation(const void* d,int n) override { if(auto xml=getXmlFromBinary(d,n)) if(xml->hasTagName(state.state.getType())) state.replaceState(ValueTree::fromXml(*xml)); }
private:
 std::atomic<float>* inParam=nullptr; std::atomic<float>* outParam=nullptr;
 SmoothedValue<float> inGain,outGain;
};

class VocalEditor final : public AudioProcessorEditor,private Timer {
public:
 explicit VocalEditor(VocalProcessor& p):AudioProcessorEditor(p),proc(p) {
  setup(input,Colour(0xff70d9f0)); setup(output,Colour(0xfff69ac6)); addAndMakeVisible(input); addAndMakeVisible(output);
  a=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"input",input);
  b=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"output",output);
  setResizable(true,true); setResizeLimits(850,560,1800,1200); setSize(1100,740); startTimerHz(30);
 }
 void resized() override {
  auto s=getLocalBounds().toFloat();
  const float sx=s.getWidth()/1504.f, sy=s.getHeight()/1011.f;
  input.setBounds(Rectangle<float>{1140*sx,575*sy,125*sx,105*sy}.toNearestInt());
  output.setBounds(Rectangle<float>{1296*sx,575*sy,125*sx,105*sy}.toNearestInt());
 }
 void paint(Graphics& real) override {
  real.saveState(); real.addTransform(AffineTransform::scale(getWidth()/1504.f,getHeight()/1011.f)); auto& g=real;
  g.fillAll(Colour(0xff141421));
  panel(g,{0,0,1504,99},0xff1b192a,0);
  text(g,"LIBERTY MUSIC SOFTWARE",{106,17,700,25},14,0xffb7b2c9,true);
  text(g,"LIBERTY VOCAL STUDIO",{106,40,850,42},34,0xfff2ecff,true);
  Path logo; for(int i=0;i<6;++i){float a=MathConstants<float>::pi/3.f*i-MathConstants<float>::halfPi;float x=58+28*std::cos(a),y=50+28*std::sin(a);if(i==0)logo.startNewSubPath(x,y);else logo.lineTo(x,y);}logo.closeSubPath();g.setColour(Colour(0xffb58af6));g.strokePath(logo,PathStrokeType(2.f));Path wave;wave.startNewSubPath(40,55);wave.lineTo(47,55);wave.lineTo(52,39);wave.lineTo(59,64);wave.lineTo(65,35);wave.lineTo(70,55);wave.lineTo(76,55);g.strokePath(wave,PathStrokeType(2.f));
  text(g,"ONE PLUGIN / 200 VOCAL CHAINS TARGET",{975,25,490,40},15,0xffb7b2c9,true);
  panel(g,{0,100,1504,66},0xff171724,0);
  text(g,"Home",{50,111,115,45},20,0xfff3efff,true);
  const char* tabs[]={"Presets","FX Rack","Vocal EQ","Space & Width","Settings"};
  for(int i=0;i<5;++i)text(g,tabs[i],{180.f+155.f*i,111,150,45},18,0xff77768c,true);
  text(g,"UI FOUNDATION",{1260,111,210,45},15,0xff82e8c5,true);
  g.setColour(Colour(0xffb68aff)); g.fillRect(40,162,100,3);
  panel(g,{26,182,1444,85},0xff232238,14);
  text(g,"STARTING POINT",{50,194,780,20},13,0xffb58af6,true);
  text(g,"Studio Starting Point",{50,216,800,37},25,0xfff3efff,true);
  text(g,"RECORD  /  CORE LATENCY: 0 SAMPLES",{1070,202,380,45},15,0xff82e8c5,true);
  panel(g,{26,281,1048,662},0xff1a1b2a,15);
  text(g,"01   PERFORMANCE SURFACE",{48,299,970,22},14,0xffb8b3cb,true);
  text(g,"Vocal Macros",{48,321,980,42},30,0xfff2effa,true);
  const char* names[]={"BODY","CLARITY","PRESENCE","DYNAMICS","COLOR","AIR","WIDTH","SPACE"};
  const unsigned colors[]={0xffb58af6,0xff73d9f2,0xfff77db8,0xffffa46e,0xffb29aff,0xff6ed8ef,0xff70e4b7,0xffef92d5};
  for(int i=0;i<8;++i) {
   const float x=48.f+253.f*(i%4), y=370.f+278.f*(i/4);
   panel(g,{x,y,242,263},0xff1d1e30,12);
   centered(g,names[i],{x,y+90,242,35},19,colors[i]);
   centered(g,"DSP pending",{x,y+128,242,26},15,0xffaaa7bd);
  }
  panel(g,{1090,281,380,662},0xff191a28,15);
  text(g,"02   SIGNAL MONITOR",{1112,299,340,22},14,0xffb8b3cb,true);
  text(g,"Input / Output",{1112,321,340,42},30,0xfff2effa,true);
  meter(g,"Input Peak",proc.inputPeak.load(),390);
  meter(g,"Output Peak",proc.outputPeak.load(),460);
  text(g,"INPUT GAIN",{1150,685,140,35},15,0xff70d9f0,true);
  text(g,"OUTPUT GAIN",{1300,685,140,35},15,0xfff69ac6,true);
  panel(g,{0,958,1504,53},0xff11131e,0);
  text(g,"LIBERTY MUSIC SOFTWARE",{26,959,350,49},14,0xffb8b3cb,true); centered(g,"One Plugin. 200 Vocal Chains. Find Your Sound.",{370,959,764,49},15,0xffb8b3cb); text(g,"VOCAL STUDIO / QA",{1280,959,220,49},14,0xffb8b3cb,true);
  real.restoreState();
 }
private:
 VocalProcessor& proc;
 Slider input,output;
 std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> a,b;
 void timerCallback() override { repaint(); }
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

#include <juce_audio_utils/juce_audio_utils.h>
#include "Gain.h"
#include "DSP/RollingPitch.h"
#include "DSP/MidiTargets.h"
#include "DSP/PitchShift.h"
#include "DSP/AdaptiveFormantShift.h"
#include "DSP/VoicedBlend.h"
#include "DSP/MusicalCorrection.h"
#include "DSP/Space_doubler.h"
#include "DSP/Space_chorus.h"
#include "DSP/Space_delay.h"
#include "DSP/SmoothSpaceModel.h"
#include "DSP/Space_reverb.h"
#include "DSP/Spectrum.h"
#include "DSP/Character.h"
#include "DSP/VocalLevelMatch.h"
#include <juce_dsp/juce_dsp.h>
#include "DSP/MacroMap.h"
#include "DSP/gate.h"
#include "DSP/eq.h"
#include "DSP/deesser.h"
#include "DSP/compressor.h"
#include "DSP/saturation.h"
#include "UI/Layout.h"
#include "UI/RotaryLook.h"
#include "UI/SettingsPage.h"
#include "UI/PitchPage.h"
#include "DSP/VocalRegister.h"
#include "UI/PresetBrowser.h"
#include "Presets/PresetApply.h"
#include "Presets/LibraryHistory.h"
#include "Presets/ProjectUserBank.h"
#include "UI/RackPage.h"
#include "UI/EqPage.h"
#include "UI/SpacePage.h"
#include <atomic>
#include <algorithm>
using namespace juce;

class VocalProcessor final : public AudioProcessor,private Timer {
public:
 const std::vector<liberty::presets::Chain> factoryBank=liberty::presets::makeBank();std::atomic<int> loadedPreset{-1};std::atomic<bool> frenchUi{true};liberty::presets::LibraryHistory presetHistory;liberty::presets::ProjectUserBank userPresets;
 bool loadFactory(int i){if(i<0||i>=int(factoryBank.size())||!liberty::presets::apply(*this,factoryBank[size_t(i)]))return false;userPresets.clearActive();loadedPreset.store(i);presetHistory.record(factoryBank[size_t(i)].id);return true;}
 String loadedName()const{auto name=userPresets.activeName();if(name.isNotEmpty())return name;int i=loadedPreset.load();return i>=0&&i<int(factoryBank.size())?String(factoryBank[size_t(i)].name):String("Studio Starting Point");}
 AudioProcessorValueTreeState state{*this,nullptr,"VocalStudio",makeLayout()};
 std::atomic<float> detectedHz{0},pitchConfidence{0},pitchCents{0};std::atomic<int> targetNote{-1},vocalRange{0},midiHeldNote{-1};
 std::atomic<float> inputPeak{0}, outputPeak{0},compReduction{0},delayReduction{0},reverbReduction{0};
 liberty::dsp::Spectrum spectrum;std::atomic<double> analyzerRate{48000.};
 VocalProcessor(): AudioProcessor(BusesProperties().withInput("Input",AudioChannelSet::stereo(),true).withOutput("Output",AudioChannelSet::stereo(),true)) {
  inParam=state.getRawParameterValue("input"); outParam=state.getRawParameterValue("output");levelMatchParam=state.getRawParameterValue("level_match");
  enabled[0]=state.getRawParameterValue("gate_enabled");values0[0]=state.getRawParameterValue("gate_threshold");values0[1]=state.getRawParameterValue("gate_range");values0[2]=state.getRawParameterValue("gate_ratio");values0[3]=state.getRawParameterValue("gate_attack");values0[4]=state.getRawParameterValue("gate_release");
  enabled[1]=state.getRawParameterValue("eq_enabled");values1[0]=state.getRawParameterValue("eq_hp");values1[1]=state.getRawParameterValue("eq_low");values1[2]=state.getRawParameterValue("eq_lowmid");values1[3]=state.getRawParameterValue("eq_mid");values1[4]=state.getRawParameterValue("eq_highmid");values1[5]=state.getRawParameterValue("eq_high");values1[6]=state.getRawParameterValue("eq_air");values1[7]=state.getRawParameterValue("eq_lp");
  enabled[2]=state.getRawParameterValue("deesser_enabled");values2[0]=state.getRawParameterValue("deesser_frequency");values2[1]=state.getRawParameterValue("deesser_threshold");values2[2]=state.getRawParameterValue("deesser_reduction");values2[3]=state.getRawParameterValue("deesser_release");
  enabled[3]=state.getRawParameterValue("compressor_enabled");values3[0]=state.getRawParameterValue("compressor_threshold");values3[1]=state.getRawParameterValue("compressor_ratio");values3[2]=state.getRawParameterValue("compressor_attack");values3[3]=state.getRawParameterValue("compressor_release");values3[4]=state.getRawParameterValue("compressor_makeup");values3[5]=state.getRawParameterValue("compressor_knee");
  enabled[4]=state.getRawParameterValue("saturation_enabled");values4[0]=state.getRawParameterValue("saturation_drive");values4[1]=state.getRawParameterValue("saturation_mix");values4[2]=state.getRawParameterValue("saturation_tone");values4[3]=state.getRawParameterValue("saturation_output");
  macroParam[0]=state.getRawParameterValue("macro_body");
  macroParam[1]=state.getRawParameterValue("macro_clarity");
  macroParam[2]=state.getRawParameterValue("macro_presence");
  macroParam[3]=state.getRawParameterValue("macro_dynamics");
  macroParam[4]=state.getRawParameterValue("macro_color");
  macroParam[5]=state.getRawParameterValue("macro_air");
  macroParam[6]=state.getRawParameterValue("macro_width");macroParam[7]=state.getRawParameterValue("macro_space");
  spaceEnabled[0]=state.getRawParameterValue("doubler_enabled");spaceParams[0][0]=state.getRawParameterValue("doubler_time");spaceParams[0][1]=state.getRawParameterValue("doubler_separation");spaceParams[0][2]=state.getRawParameterValue("doubler_mod");spaceParams[0][3]=state.getRawParameterValue("doubler_rate");spaceParams[0][4]=state.getRawParameterValue("doubler_width");spaceParams[0][5]=state.getRawParameterValue("doubler_mix");
  spaceEnabled[1]=state.getRawParameterValue("chorus_enabled");spaceParams[1][0]=state.getRawParameterValue("chorus_rate");spaceParams[1][1]=state.getRawParameterValue("chorus_depth");spaceParams[1][2]=state.getRawParameterValue("chorus_width");spaceParams[1][3]=state.getRawParameterValue("chorus_feedback");spaceParams[1][4]=state.getRawParameterValue("chorus_mix");
  spaceEnabled[2]=state.getRawParameterValue("delay_enabled");spaceParams[2][0]=state.getRawParameterValue("delay_time");spaceParams[2][1]=state.getRawParameterValue("delay_feedback");spaceParams[2][2]=state.getRawParameterValue("delay_lowcut");spaceParams[2][3]=state.getRawParameterValue("delay_highcut");spaceParams[2][4]=state.getRawParameterValue("delay_width");spaceParams[2][5]=state.getRawParameterValue("delay_duck");spaceParams[2][6]=state.getRawParameterValue("delay_mix");spaceParams[2][7]=state.getRawParameterValue("delay_duck_threshold");spaceParams[2][8]=state.getRawParameterValue("delay_duck_range");spaceParams[2][9]=state.getRawParameterValue("delay_duck_attack");spaceParams[2][10]=state.getRawParameterValue("delay_duck_release");spaceParams[2][11]=state.getRawParameterValue("delay_duck_hold");
  spaceEnabled[3]=state.getRawParameterValue("reverb_enabled");spaceParams[3][0]=state.getRawParameterValue("reverb_predelay");spaceParams[3][1]=state.getRawParameterValue("reverb_decay");spaceParams[3][2]=state.getRawParameterValue("reverb_size");spaceParams[3][3]=state.getRawParameterValue("reverb_diffusion");spaceParams[3][4]=state.getRawParameterValue("reverb_damping");spaceParams[3][5]=state.getRawParameterValue("reverb_width");spaceParams[3][6]=state.getRawParameterValue("reverb_duck");spaceParams[3][7]=state.getRawParameterValue("reverb_mix");spaceParams[3][8]=state.getRawParameterValue("reverb_duck_threshold");spaceParams[3][9]=state.getRawParameterValue("reverb_duck_range");spaceParams[3][10]=state.getRawParameterValue("reverb_duck_attack");spaceParams[3][11]=state.getRawParameterValue("reverb_duck_release");spaceParams[3][12]=state.getRawParameterValue("reverb_duck_hold");
  delayModel=state.getRawParameterValue("delay_model");reverbModel=state.getRawParameterValue("reverb_model");
  pitchAnalysis=state.getRawParameterValue("pitch_analysis_enabled");pitchFormants=state.getRawParameterValue("pitch_formants_qa");pitchMidi=state.getRawParameterValue("pitch_midi_target");
  pitchStudio=state.getRawParameterValue("pitch_studio");pitchRoot=state.getRawParameterValue("pitch_root");pitchScale=state.getRawParameterValue("pitch_scale");pitchTuning=state.getRawParameterValue("pitch_tuning");pitchAmount=state.getRawParameterValue("pitch_amount");pitchSpeed=state.getRawParameterValue("pitch_speed");pitchHuman=state.getRawParameterValue("pitch_humanize");pitchMode=state.getRawParameterValue("pitch_mode");
  compModel=state.getRawParameterValue("compressor_model");satModel=state.getRawParameterValue("saturation_model");setLatencySamples(0);
  ensureModeTimer();
 }
 ~VocalProcessor() override {stopTimer();}
 // The host latency notification belongs on the message thread, never the audio callback.
 void ensureModeTimer(){if(MessageManager::getInstanceWithoutCreating()!=nullptr&&!isTimerRunning())startTimerHz(30);}
 void refreshProcessingMode(){const auto sr=preparedRate.load(std::memory_order_acquire);if(sr<=0)return;const int requested=requestedProcessing();if(requested==liveProcessing.load(std::memory_order_acquire))return;setLatencySamples((requested&1)?int(std::round(sr*.025)):0);liveProcessing.store(requested,std::memory_order_release);}
 int requestedProcessing()const noexcept{return pitchStudio->load()>.5f?(pitchFormants->load()>.5f?3:1):0;}
 bool activeStudio()const noexcept{return (liveProcessing.load(std::memory_order_acquire)&1)!=0;}
 static AudioProcessorValueTreeState::ParameterLayout makeLayout() {
  AudioProcessorValueTreeState::ParameterLayout p;
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"input",1},"Input Gain",NormalisableRange<float>{-24.f,24.f,.1f},0.f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"output",1},"Output Gain",NormalisableRange<float>{-24.f,24.f,.1f},0.f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"gate_enabled",1},"GATE & EXPANDER QA Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"gate_threshold",1},"gate Threshold",NormalisableRange<float>{-80.0f,-10.0f,1.0f},-45.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"gate_range",1},"gate Range",NormalisableRange<float>{0.0f,80.0f,1.0f},24.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"gate_ratio",1},"gate Ratio",NormalisableRange<float>{1.0f,10.0f,0.1f},3.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"gate_attack",1},"gate Attack ms",NormalisableRange<float>{0.1f,100.0f,0.1f},3.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"gate_release",1},"gate Release ms",NormalisableRange<float>{5.0f,500.0f,1.0f},100.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"eq_enabled",1},"8-BAND VOCAL EQ QA Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_hp",1},"eq High pass Hz",NormalisableRange<float>{20.0f,300.0f,1.0f},75.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_low",1},"eq Low shelf dB",NormalisableRange<float>{-12.0f,12.0f,0.1f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_lowmid",1},"eq Low mid dB",NormalisableRange<float>{-12.0f,12.0f,0.1f},-2.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_mid",1},"eq Mid dB",NormalisableRange<float>{-12.0f,12.0f,0.1f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_highmid",1},"eq High mid dB",NormalisableRange<float>{-12.0f,12.0f,0.1f},2.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_high",1},"eq High shelf dB",NormalisableRange<float>{-12.0f,12.0f,0.1f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_air",1},"eq Air band dB",NormalisableRange<float>{-12.0f,12.0f,0.1f},2.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"eq_lp",1},"eq Low pass Hz",NormalisableRange<float>{6000.0f,20000.0f,1.0f},20000.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"deesser_enabled",1},"PROFESSIONAL DE-ESSER QA Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"deesser_frequency",1},"deesser Detection Hz",NormalisableRange<float>{2500.0f,12000.0f,50.0f},5500.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"deesser_threshold",1},"deesser Threshold dB",NormalisableRange<float>{-60.0f,0.0f,1.0f},-26.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"deesser_reduction",1},"deesser Max reduction dB",NormalisableRange<float>{0.0f,18.0f,0.1f},9.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"deesser_release",1},"deesser Release ms",NormalisableRange<float>{10.0f,300.0f,1.0f},65.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"compressor_enabled",1},"VOCAL COMPRESSOR QA Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_threshold",1},"compressor Threshold dB",NormalisableRange<float>{-60.0f,0.0f,1.0f},-20.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_ratio",1},"compressor Ratio",NormalisableRange<float>{1.0f,20.0f,0.1f},4.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_attack",1},"compressor Attack ms",NormalisableRange<float>{0.1f,100.0f,0.1f},5.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_release",1},"compressor Release ms",NormalisableRange<float>{5.0f,500.0f,1.0f},80.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_makeup",1},"compressor Makeup dB",NormalisableRange<float>{-12.0f,18.0f,0.1f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"compressor_knee",1},"compressor Knee dB",NormalisableRange<float>{0.0f,18.0f,0.1f},6.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"saturation_enabled",1},"ANALOG SATURATION QA Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"saturation_drive",1},"saturation Drive dB",NormalisableRange<float>{0.0f,24.0f,0.1f},12.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"saturation_mix",1},"saturation Mix",NormalisableRange<float>{0.0f,100.0f,1.0f},100.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"saturation_tone",1},"saturation Tone",NormalisableRange<float>{-100.0f,100.0f,1.0f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"saturation_output",1},"saturation Trim dB",NormalisableRange<float>{-18.0f,12.0f,0.1f},0.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_body",1},"Body",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_clarity",1},"Clarity",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_presence",1},"Presence",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_dynamics",1},"Dynamics",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_color",1},"Color",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_air",1},"Air",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"compressor_model",1},"Compressor Character",StringArray{"Clean Digital","Optical","FET","VCA","Tube","Modern Vocal"},0));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"saturation_model",1},"Saturation Character",StringArray{"Warm Tube","Tape","Console","Vintage Preamp","Modern Harmonics","Aggressive Drive"},0));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"doubler_enabled",1},"doubler Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"doubler_time",1},"doubler Time ms",NormalisableRange<float>{8.0f,35.0f,0.1f},18.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"doubler_separation",1},"doubler Separation ms",NormalisableRange<float>{0.0f,15.0f,0.1f},8.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"doubler_mod",1},"doubler Modulation ms",NormalisableRange<float>{0.0f,3.0f,0.1f},1.2f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"doubler_rate",1},"doubler Rate Hz",NormalisableRange<float>{0.1f,2.0f,0.01f},0.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"doubler_width",1},"doubler Width %",NormalisableRange<float>{0.0f,150.0f,1.0f},100.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"doubler_mix",1},"doubler Mix %",NormalisableRange<float>{0.0f,100.0f,1.0f},25.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"chorus_enabled",1},"chorus Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"chorus_rate",1},"chorus Rate Hz",NormalisableRange<float>{0.1f,5.0f,0.01f},0.8f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"chorus_depth",1},"chorus Depth ms",NormalisableRange<float>{0.1f,8.0f,0.1f},3.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"chorus_width",1},"chorus Width %",NormalisableRange<float>{0.0f,150.0f,1.0f},100.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"chorus_feedback",1},"chorus Feedback %",NormalisableRange<float>{-50.0f,50.0f,1.0f},10.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"chorus_mix",1},"chorus Mix %",NormalisableRange<float>{0.0f,100.0f,1.0f},25.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"delay_enabled",1},"delay Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_time",1},"delay Time ms",NormalisableRange<float>{20.0f,2000.0f,1.0f},250.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_feedback",1},"delay Feedback %",NormalisableRange<float>{0.0f,85.0f,1.0f},30.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_lowcut",1},"delay Low cut Hz",NormalisableRange<float>{20.0f,1000.0f,1.0f},120.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_highcut",1},"delay High cut Hz",NormalisableRange<float>{1000.0f,20000.0f,10.0f},7000.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_width",1},"delay Width %",NormalisableRange<float>{0.0f,150.0f,1.0f},100.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_duck",1},"delay Ducking %",NormalisableRange<float>{0.0f,100.0f,1.0f},50.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_mix",1},"delay Mix %",NormalisableRange<float>{0.0f,100.0f,1.0f},20.0f));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"delay_model",1},"delay Algorithm",StringArray{"Mono","Stereo","Ping Pong","Slapback","Multi Tap","Filtered Echo"},0));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_duck_threshold",1},"delay Ducking Threshold dB",NormalisableRange<float>{-60.0f,-6.0f,0.1f},-30.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_duck_range",1},"delay Ducking Range dB",NormalisableRange<float>{0.0f,36.0f,0.1f},18.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_duck_attack",1},"delay Ducking Attack ms",NormalisableRange<float>{0.1f,100.0f,0.1f},5.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_duck_release",1},"delay Ducking Release ms",NormalisableRange<float>{20.0f,1500.0f,1.0f},180.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"delay_duck_hold",1},"delay Ducking Hold ms",NormalisableRange<float>{0.0f,250.0f,1.0f},25.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"reverb_enabled",1},"reverb Enable",false));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_predelay",1},"reverb Pre delay ms",NormalisableRange<float>{0.0f,200.0f,1.0f},24.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_decay",1},"reverb Decay s",NormalisableRange<float>{0.2f,12.0f,0.1f},1.25f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_size",1},"reverb Size %",NormalisableRange<float>{20.0f,100.0f,1.0f},45.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_diffusion",1},"reverb Diffusion %",NormalisableRange<float>{0.0f,100.0f,1.0f},72.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_damping",1},"reverb Damping %",NormalisableRange<float>{0.0f,100.0f,1.0f},48.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_width",1},"reverb Width %",NormalisableRange<float>{0.0f,150.0f,1.0f},80.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_duck",1},"reverb Ducking %",NormalisableRange<float>{0.0f,100.0f,1.0f},55.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_mix",1},"reverb Mix %",NormalisableRange<float>{0.0f,100.0f,1.0f},10.0f));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"reverb_model",1},"reverb Algorithm",StringArray{"Vocal Room","Studio Chamber","Bright Plate","Dark Plate","Small Hall","Large Hall","Ambience","Vocal Cathedral"},0));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_duck_threshold",1},"reverb Ducking Threshold dB",NormalisableRange<float>{-60.0f,-6.0f,0.1f},-30.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_duck_range",1},"reverb Ducking Range dB",NormalisableRange<float>{0.0f,36.0f,0.1f},18.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_duck_attack",1},"reverb Ducking Attack ms",NormalisableRange<float>{0.1f,100.0f,0.1f},8.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_duck_release",1},"reverb Ducking Release ms",NormalisableRange<float>{20.0f,1500.0f,1.0f},250.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"reverb_duck_hold",1},"reverb Ducking Hold ms",NormalisableRange<float>{0.0f,250.0f,1.0f},25.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_width",1},"Width",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"macro_space",1},"Space",NormalisableRange<float>{0.f,1.f,.001f},.5f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"pitch_analysis_enabled",1},"Pitch Analysis QA",false));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"pitch_studio",1},"Processing Mode",StringArray{"Record","Studio QA"},0,AudioParameterChoiceAttributes{}.withAutomatable(false)));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"pitch_root",1},"Pitch Key",StringArray{"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"},0));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"pitch_scale",1},"Pitch Scale",StringArray{"Chromatic","Major","Minor","Harmonic Minor","Melodic Minor","Major Pentatonic","Minor Pentatonic","Dorian","Phrygian","Mixolydian","Blues"},0));
  p.add(std::make_unique<AudioParameterChoice>(ParameterID{"pitch_mode",1},"Pitch Character",StringArray{"Natural","Hard Tune"},0));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"pitch_tuning",1},"Pitch Tuning Hz",NormalisableRange<float>{430.0f,450.0f,0.1f},440.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"pitch_amount",1},"Pitch Amount %",NormalisableRange<float>{0.0f,100.0f,1.0f},75.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"pitch_speed",1},"Pitch Retune ms",NormalisableRange<float>{0.1f,150.0f,0.1f},35.0f));
  p.add(std::make_unique<AudioParameterFloat>(ParameterID{"pitch_humanize",1},"Pitch Humanize %",NormalisableRange<float>{0.0f,100.0f,1.0f},50.0f));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"pitch_midi_target",1},"Pitch MIDI Target",false));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"pitch_formants_qa",1},"Adaptive Formants QA (restart)",false,AudioParameterBoolAttributes{}.withAutomatable(false)));
  p.add(std::make_unique<AudioParameterBool>(ParameterID{"level_match",1},"Vocal Level Match",false));
  return p;
 }
 const String getName() const override { return "LIBERTY VOCAL STUDIO"; }
 bool acceptsMidi() const override { return true; }
 bool producesMidi() const override { return false; }
 bool isMidiEffect() const override { return false; }
 double getTailLengthSeconds() const override { return 100.; }
 int getNumPrograms() override { return 1; }
 int getCurrentProgram() override { return 0; }
 void setCurrentProgram(int) override {}
 const String getProgramName(int) override { return {}; }
 void changeProgramName(int,const String&) override {}
 bool isBusesLayoutSupported(const BusesLayout& l) const override {
  const auto in=l.getMainInputChannelSet(), out=l.getMainOutputChannelSet();
  return (in==AudioChannelSet::mono() && (out==AudioChannelSet::mono() || out==AudioChannelSet::stereo())) || (in==AudioChannelSet::stereo() && out==AudioChannelSet::stereo());
 }
 void prepareToPlay(double sr,int) override {
  preparedRate.store(0,std::memory_order_release);midiTargets.reset();midiHeldNote.store(-1);studioActive=pitchStudio->load()>.5f;pitchShifter.prepare(sr);formantActive=studioActive&&pitchFormants->load()>.5f;formantShifter.prepare(sr);voicedBlend.prepare(sr,pitchShifter.referenceDelaySamples());correction.prepare(sr);pitchRatio.reset(sr,.015);pitchRatio.setCurrentAndTargetValue(1.f);pitchElapsed=0;
  registerTracker.reset();targetNote.store(-1);vocalRange.store(0);pitchCents.store(0);rollingPitch.prepare(sr);pitchWasOn=false;detectedHz.store(0);pitchConfidence.store(0);doublerKernel.prepare(sr);chorusKernel.prepare(sr);delayKernel.prepare(sr);reverbKernel.prepare(sr);spaceReady=false;delayReduction.store(0);reverbReduction.store(0);for(size_t i=0;i<4;++i){spaceWet[i].reset(sr,.02);spaceWet[i].setCurrentAndTargetValue(spaceEnabled[i]->load());for(auto& s:spaceSmooth[i])s.reset(sr,.035);}
  analyzerRate.store(sr);compReduction.store(0);controlCountdown=0;controlsInitialised=false;for(auto& bank:controls)for(auto& value:bank)value.reset(sr,.025);
  kernel0.prepare(sr);wet[0].reset(sr,.02);wet[0].setCurrentAndTargetValue(enabled[0]->load());
  kernel1.prepare(sr);wet[1].reset(sr,.02);wet[1].setCurrentAndTargetValue(enabled[1]->load());
  kernel2.prepare(sr);wet[2].reset(sr,.02);wet[2].setCurrentAndTargetValue(enabled[2]->load());
  kernel3.prepare(sr);wet[3].reset(sr,.02);wet[3].setCurrentAndTargetValue(enabled[3]->load());
  kernel4.prepare(sr);wet[4].reset(sr,.02);wet[4].setCurrentAndTargetValue(enabled[4]->load());
  levelMatcher.prepare(sr);levelMatchWet.reset(sr,.025);levelMatchWet.setCurrentAndTargetValue(levelMatchParam->load());
  inGain.reset(sr,.015); outGain.reset(sr,.015);
  inGain.setCurrentAndTargetValue(liberty::dbToGain(inParam->load()));
  outGain.setCurrentAndTargetValue(liberty::dbToGain(outParam->load()));
  inputPeak.store(0); outputPeak.store(0); setLatencySamples(studioActive?int(std::round(pitchShifter.referenceDelaySamples())):0);liveProcessing.store(studioActive?(formantActive?3:1):0,std::memory_order_release);preparedRate.store(sr,std::memory_order_release);
 }
 void releaseResources() override {preparedRate.store(0,std::memory_order_release);}
 void processBlock(AudioBuffer<float>& b,MidiBuffer& midi) override {
  // Commit a message-thread mode change at a block boundary. All delay storage
  // was allocated in prepareToPlay; reset in place without allocation.
  const int selected=liveProcessing.load(std::memory_order_acquire);const bool studio=(selected&1)!=0,formant=(selected&2)!=0;
  if(studio!=studioActive||formant!=formantActive){studioActive=studio;formantActive=formant;const double rate=analyzerRate.load();pitchShifter.reset();if(formant)formantShifter.reset(rate);voicedBlend.reset();correction.prepare(rate);pitchRatio.setCurrentAndTargetValue(1.f);pitchElapsed=0;pitchCents.store(0);targetNote.store(-1);}
  auto event=midi.begin();const auto end=midi.end();const bool midiOn=pitchMidi->load(std::memory_order_relaxed)>.5f;
  ScopedNoDenormals noDenormals;
  for(int c=getTotalNumInputChannels();c<b.getNumChannels();++c) b.clear(c,0,b.getNumSamples());
  inGain.setTargetValue(liberty::dbToGain(inParam->load()));
  outGain.setTargetValue(liberty::dbToGain(outParam->load()));levelMatchWet.setTargetValue(levelMatchParam->load());
  std::array<float,5> p0{};for(size_t j=0;j<p0.size();++j)p0[j]=values0[j]->load(std::memory_order_relaxed);wet[0].setTargetValue(enabled[0]->load(std::memory_order_relaxed));
  std::array<float,8> p1{};for(size_t j=0;j<p1.size();++j)p1[j]=values1[j]->load(std::memory_order_relaxed);wet[1].setTargetValue(enabled[1]->load(std::memory_order_relaxed));
  std::array<float,4> p2{};for(size_t j=0;j<p2.size();++j)p2[j]=values2[j]->load(std::memory_order_relaxed);wet[2].setTargetValue(enabled[2]->load(std::memory_order_relaxed));
  std::array<float,6> p3{};for(size_t j=0;j<p3.size();++j)p3[j]=values3[j]->load(std::memory_order_relaxed);wet[3].setTargetValue(enabled[3]->load(std::memory_order_relaxed));
  std::array<float,4> p4{};for(size_t j=0;j<p4.size();++j)p4[j]=values4[j]->load(std::memory_order_relaxed);wet[4].setTargetValue(enabled[4]->load(std::memory_order_relaxed));
  auto m=[&](int i){return macroParam[(size_t)i]->load(std::memory_order_relaxed);};
  using liberty::dsp::mapped;
  p1[1]=mapped(p1[1],m(0),5,-12,12);p1[2]=mapped(p1[2],m(1),-5,-12,12);p1[4]=mapped(p1[4],m(2),5,-12,12);p1[6]=mapped(p1[6],m(5),5,-12,12);
  p3[1]=mapped(p3[1],m(3),3,1,20);p4[0]=mapped(p4[0],m(4),9,0,24);
  auto setTargets=[&](size_t stage,const auto& values){for(size_t j=0;j<values.size();++j){auto& s=controls[stage][j];if(!controlsInitialised)s.setCurrentAndTargetValue(values[j]);else s.setTargetValue(values[j]);}};
  setTargets(0,p0);setTargets(1,p1);setTargets(2,p2);setTargets(3,p3);setTargets(4,p4);controlsInitialised=true;
  kernel3.setModel(int(compModel->load()));kernel4.setModel(int(satModel->load()));
  std::array<std::array<float,13>,4> targets{};for(size_t i=0;i<4;++i){spaceWet[i].setTargetValue(spaceEnabled[i]->load());for(size_t j=0;j<13;++j)if(spaceParams[i][j])targets[i][j]=spaceParams[i][j]->load();}
  const float widthMacro=m(6),spaceMacro=m(7);const size_t widthIndices[]={4,2,4,5},mixIndices[]={5,4,6,7};
  for(size_t i=0;i<4;++i){targets[i][widthIndices[i]]=std::clamp(targets[i][widthIndices[i]]*2.f*widthMacro,0.f,150.f);targets[i][mixIndices[i]]=std::clamp(targets[i][mixIndices[i]]*2.f*spaceMacro,0.f,100.f);for(size_t j=0;j<13;++j){if(!spaceReady)spaceSmooth[i][j].setCurrentAndTargetValue(targets[i][j]);else spaceSmooth[i][j].setTargetValue(targets[i][j]);}}spaceReady=true;
  delayKernel.setModel(int(delayModel->load()));reverbKernel.setModel(int(reverbModel->load()));
  const bool pitchOn=studioActive||midiOn||pitchAnalysis->load(std::memory_order_relaxed)>.5f;if(pitchOn&&!pitchWasOn)rollingPitch.prepare(analyzerRate.load());if(!pitchOn&&pitchWasOn){detectedHz.store(0);pitchConfidence.store(0);}pitchWasOn=pitchOn;
  int held=midiOn?midiTargets.note():-1;midiHeldNote.store(held,std::memory_order_relaxed);
  float ip=0.f,op=0.f,gr=0.f;
  for(int i=0;i<b.getNumSamples();++i) {
   if(controlCountdown==0){
    auto tick=[&](size_t stage,auto& kernel){float v[8]{};for(size_t j=0;j<8;++j)v[j]=controls[stage][j].skip(16);kernel.configure(v);};
    tick(0,kernel0);tick(1,kernel1);tick(2,kernel2);tick(3,kernel3);tick(4,kernel4);float spatial[4][13]{};for(size_t j=0;j<4;++j)for(size_t k=0;k<13;++k)spatial[j][k]=spaceSmooth[j][k].skip(16);doublerKernel.configure(spatial[0]);chorusKernel.configure(spatial[1]);delayKernel.configure(spatial[2]);reverbKernel.configure(spatial[3]);controlCountdown=16;
   }--controlCountdown;
   const float a=inGain.getNextValue(), z=outGain.getNextValue();
   while(event!=end&&(*event).samplePosition<=i){auto msg=(*event).getMessage();if(msg.isNoteOn())midiTargets.on(msg.getChannel(),msg.getNoteNumber());else if(msg.isNoteOff())midiTargets.off(msg.getChannel(),msg.getNoteNumber());else if(msg.isAllNotesOff()||msg.isAllSoundOff())midiTargets.clear(msg.getChannel());++event;held=midiOn?midiTargets.note():-1;midiHeldNote.store(held,std::memory_order_relaxed);}
   const int n=std::min(2,b.getNumChannels());float frame[2]{};for(int c=0;c<n;++c){frame[c]=b.getSample(getTotalNumInputChannels()==1?0:c,i)*a;ip=std::max(ip,std::abs(frame[c]));}
   const float reference[2]{frame[0],frame[1]};
   auto stage=[&](auto& kernel,auto& smooth){float f[2]{frame[0],frame[1]};kernel.process(f,n);const float w=smooth.getNextValue();for(int c=0;c<n;++c)frame[c]+=w*(f[c]-frame[c]);};
   stage(kernel0,wet[0]);stage(kernel1,wet[1]);stage(kernel2,wet[2]);stage(kernel3,wet[3]);gr=std::max(gr,kernel3.reduction()*wet[3].getCurrentValue());stage(kernel4,wet[4]);
   if(pitchOn&&n>0){++pitchElapsed;if(rollingPitch.push(frame[0])){auto e=rollingPitch.result();detectedHz.store(e.hz,std::memory_order_relaxed);pitchConfidence.store(e.confidence,std::memory_order_relaxed);vocalRange.store(int(registerTracker.update(e.hz,e.confidence)));if(studioActive){if(e.confidence>=.82f){pitchShifter.setFundamental(e.hz);if(formantActive)formantShifter.setFundamental(e.hz);}float cents=correction.update(e.hz,e.confidence,int(pitchRoot->load()),liberty::pitch::Scale(int(pitchScale->load())),pitchTuning->load(),pitchAmount->load()*.01f,pitchSpeed->load(),pitchHuman->load()*.01f,int(pitchMode->load()),pitchElapsed,held);pitchCents.store(cents);targetNote.store(correction.note());pitchRatio.setTargetValue(std::exp2(cents/1200.f));}pitchElapsed=0;}}
   if(studioActive){float original[2]{frame[0],frame[1]};float ratio=pitchRatio.getNextValue();if(formantActive){formantShifter.setRatio(ratio);formantShifter.process(frame,n);}else{pitchShifter.setRatio(ratio);pitchShifter.process(frame,n);}voicedBlend.process(original,frame,n,detectedHz.load(std::memory_order_relaxed)>0&&pitchConfidence.load(std::memory_order_relaxed)>=.82f); }
   const float dry[2]{frame[0],frame[1]};const float detector=std::max(std::abs(dry[0]),std::abs(dry[1]));
   auto addReturn=[&](auto& kernel,size_t index){float f[2]{dry[0],dry[1]};if constexpr(requires{kernel.process(f,n,detector);})kernel.process(f,n,detector);else kernel.process(f,n);float w=spaceWet[index].getNextValue();for(int c=0;c<n;++c)frame[c]+=w*(f[c]-dry[c]);};
   addReturn(doublerKernel,0);addReturn(chorusKernel,1);addReturn(delayKernel,2);addReturn(reverbKernel,3);
   const float levelWet=levelMatchWet.getNextValue();
   // Track continuously for a smooth enable/disable, manual output gain remains independent.
   const float match=levelMatcher.match(reference,frame,n);const float scale=z*(1.f+levelWet*(match-1.f));
   float output[2]{frame[0]*scale,frame[1]*scale};const float guard=levelMatcher.protect(output,n);const float protection=1.f+levelWet*(guard-1.f);
   for(int c=0;c<n;++c){const float y=output[c]*protection;b.setSample(c,i,y);op=std::max(op,std::abs(y));}
   if(n>0)spectrum.push(b.getSample(0,i));
  }
  inputPeak.store(ip,std::memory_order_relaxed); outputPeak.store(op,std::memory_order_relaxed);compReduction.store(gr,std::memory_order_relaxed);delayReduction.store(delayKernel.duckReductionDb()*spaceWet[2].getCurrentValue());reverbReduction.store(reverbKernel.duckReductionDb()*spaceWet[3].getCurrentValue());
 }
 bool hasEditor() const override { return true; }
 AudioProcessorEditor* createEditor() override;
 void getStateInformation(MemoryBlock& b) override { auto snapshot=state.copyState();snapshot.setProperty("uiLanguage",frenchUi.load()?"fr":"en",nullptr);int i=loadedPreset.load();snapshot.setProperty("factoryPresetId",i>=0&&i<int(factoryBank.size())?String(factoryBank[size_t(i)].id):String(),nullptr);auto h=presetHistory.snapshot();StringArray stars,recent;for(auto& id:h.favorites)stars.add(String(id));for(auto& id:h.recent)recent.add(String(id));snapshot.setProperty("factoryFavorites",stars.joinIntoString(","),nullptr);snapshot.setProperty("factoryRecent",recent.joinIntoString(","),nullptr);auto old=snapshot.getChildWithName("LibertyUserPresets");if(old.isValid())snapshot.removeChild(old,nullptr);snapshot.addChild(userPresets.snapshot(),-1,nullptr);if(auto xml=snapshot.createXml())copyXmlToBinary(*xml,b); }
 void setStateInformation(const void* d,int n) override {if(auto xml=getXmlFromBinary(d,n))if(xml->hasTagName(state.state.getType())){auto restored=ValueTree::fromXml(*xml);auto userRoot=restored.getChildWithName("LibertyUserPresets");if(!userPresets.restore(userRoot,*this))return;if(userRoot.isValid())restored.removeChild(userRoot,nullptr);if(!restored.getChildWithProperty("id","level_match").isValid()){auto legacy=state.copyState().getChildWithProperty("id","level_match").createCopy();if(legacy.isValid()){legacy.setProperty("value",0.f,nullptr);restored.addChild(legacy,-1,nullptr);}}auto id=restored.getProperty("factoryPresetId").toString();int i=-1;for(size_t k=0;k<factoryBank.size();++k)if(id==String(factoryBank[k].id)){i=int(k);break;}liberty::presets::LibraryHistory::Snapshot h;for(auto& id:StringArray::fromTokens(restored.getProperty("factoryFavorites").toString(),",",""))h.favorites.push_back(id.toStdString());for(auto& id:StringArray::fromTokens(restored.getProperty("factoryRecent").toString(),",",""))h.recent.push_back(id.toStdString());presetHistory.restore(std::move(h),factoryBank);frenchUi.store(restored.getProperty("uiLanguage","fr").toString()!="en");state.replaceState(restored);loadedPreset.store(i);}}
private:
 void timerCallback() override {refreshProcessingMode();}
 std::atomic<double> preparedRate{0};std::atomic<int> liveProcessing{0};
 std::atomic<float>* inParam=nullptr; std::atomic<float>* outParam=nullptr;
 liberty::pitch::MidiTargets midiTargets;std::atomic<float>* pitchMidi=nullptr;liberty::pitch::VoicedBlend voicedBlend;liberty::pitch::GrainShift pitchShifter;liberty::pitch::AdaptiveFormantShift formantShifter;std::atomic<float>* pitchFormants=nullptr;bool formantActive=false;liberty::pitch::MusicalCorrection correction;SmoothedValue<float> pitchRatio;bool studioActive=false;int pitchElapsed=0;
 std::atomic<float>* pitchStudio=nullptr;std::atomic<float>* pitchRoot=nullptr;std::atomic<float>* pitchScale=nullptr;std::atomic<float>* pitchTuning=nullptr;std::atomic<float>* pitchAmount=nullptr;std::atomic<float>* pitchSpeed=nullptr;std::atomic<float>* pitchHuman=nullptr;std::atomic<float>* pitchMode=nullptr;
 liberty::pitch::RegisterTracker registerTracker;liberty::pitch::RollingDetector rollingPitch;std::atomic<float>* pitchAnalysis=nullptr;bool pitchWasOn=false;
 SmoothedValue<float> inGain,outGain,levelMatchWet;
 liberty::dsp::VocalLevelMatch levelMatcher;std::atomic<float>* levelMatchParam=nullptr;
 std::array<SmoothedValue<float>,5> wet;
 std::array<std::array<SmoothedValue<float>,8>,5> controls;
 int controlCountdown=0;bool controlsInitialised=false;
 std::array<std::atomic<float>*,5> enabled{};
 std::array<std::atomic<float>*,8> macroParam{};
 std::array<std::atomic<float>*,4> spaceEnabled{};std::array<std::array<std::atomic<float>*,13>,4> spaceParams{};std::array<SmoothedValue<float>,4> spaceWet;std::array<std::array<SmoothedValue<float>,13>,4> spaceSmooth;bool spaceReady=false;std::atomic<float>* delayModel=nullptr;std::atomic<float>* reverbModel=nullptr;
 liberty::space::doubler::Kernel doublerKernel;
 liberty::space::chorus::Kernel chorusKernel;
 liberty::space::SmoothModel<liberty::space::delay::Kernel> delayKernel;
 liberty::space::SmoothModel<liberty::space::reverb::Kernel> reverbKernel;
 liberty::dsp::gate::Kernel kernel0;std::array<std::atomic<float>*,5> values0{};
 liberty::dsp::eq::Kernel kernel1;std::array<std::atomic<float>*,8> values1{};
 liberty::dsp::deesser::Kernel kernel2;std::array<std::atomic<float>*,4> values2{};
 liberty::dsp::Character<liberty::dsp::compressor::Kernel,6> kernel3;std::array<std::atomic<float>*,6> values3{};
 liberty::dsp::Character<liberty::dsp::saturation::Kernel,4> kernel4;std::atomic<float>* compModel=nullptr;std::atomic<float>* satModel=nullptr;std::array<std::atomic<float>*,4> values4{};
};

class VocalEditor final : public AudioProcessorEditor,private Timer {
public:
 explicit VocalEditor(VocalProcessor& p):AudioProcessorEditor(p),proc(p),presets(p.factoryBank,p.presetHistory,p,p.userPresets,[this]{proc.loadedPreset.store(-1);repaint();},[this](int i){bool ok=proc.loadFactory(i);if(ok)repaint();return ok;}),rack(p.state),eq(p.state),space(p.state,p.delayReduction,p.reverbReduction),pitch(p.state,p.detectedHz,p.pitchConfidence,p.pitchCents,p.targetNote,p.vocalRange,p.midiHeldNote) {
  proc.ensureModeTimer();
  setup(input,Colour(0xff70d9f0)); setup(output,Colour(0xfff69ac6)); input.setName("Input gain");output.setName("Output gain");input.setTooltip("Input gain (dB)");output.setTooltip("Output gain (dB)"); addAndMakeVisible(input); addAndMakeVisible(output);
  a=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"input",input);
  b=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,"output",output);
  input.setLookAndFeel(&rotary);output.setLookAndFeel(&rotary);
  const char* macroIds[]={"macro_body","macro_clarity","macro_presence","macro_dynamics","macro_color","macro_air","macro_width","macro_space"};const unsigned macroColors[]={0xffb58af6,0xff73d9f2,0xfff77db8,0xffffa46e,0xffb29aff,0xff6ed8ef,0xff70e4bd,0xffed91d5};
  for(size_t i=0;i<macros.size();++i){auto& s=macros[i];setup(s,Colour(macroColors[i]));s.setTextBoxStyle(Slider::NoTextBox,false,0,0);s.setTextValueSuffix("");s.setDoubleClickReturnValue(true,.5);s.setName(String(macroIds[i]));s.setTooltip(String(macroIds[i]).replace("_"," "));s.setLookAndFeel(&rotary);addAndMakeVisible(s);macroAttachments[i]=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,macroIds[i],s);}
  const char* names[]={"Home","Presets","FX Rack","Vocal EQ","Space & Width","Settings","Vocal Pitch"};
  for(int i=0;i<7;++i){auto& tab=nav[(size_t)i];tab.setButtonText(names[i]);tab.setComponentID("nav-"+String(i));style(tab);tab.setLookAndFeel(&rotary);tab.onClick=[this,i]{setPage(i);};addAndMakeVisible(tab);}
  easy.setButtonText("Easy");pro.setButtonText("Pro");style(easy);style(pro);easy.setLookAndFeel(&rotary);pro.setLookAndFeel(&rotary);addAndMakeVisible(easy);addAndMakeVisible(pro);
  language.setComponentID("ui-language");language.setName("Language / Langue");language.addItem(liberty::ui::utf8(u8"Fran\u00e7ais"),1);language.addItem("English",2);language.setColour(ComboBox::backgroundColourId,Colour(0xff191827));language.setColour(ComboBox::textColourId,Colour(0xfff2ecff));addAndMakeVisible(language);language.onChange=[this]{proc.frenchUi.store(language.getSelectedId()!=2);applyLanguage();};applyLanguage();
  easy.onClick=[this]{setMode(false);};pro.onClick=[this]{setMode(true);};
  addChildComponent(presets);addChildComponent(rack);addChildComponent(eq);addChildComponent(space);addChildComponent(settings);addChildComponent(pitch);
  setLookAndFeel(&rotary);liberty::ui::attachProMenus(*this,&rotary);
  settings.onSize=[this](int w){setSize(w,liberty::ui::heightFor(w));};
  settings.onReset=[this]{resetGains();};
  levelMatchAttachment=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(p.state,"level_match",settings.levelMatchButton());
  setResizable(true,true);setResizeLimits(900,liberty::ui::heightFor(900),1800,liberty::ui::heightFor(1800));if(auto* c=getConstrainer())c->setFixedAspectRatio(1504.0/1011.0);setSize(1200,liberty::ui::heightFor(1200));setMode(false);startTimerHz(30);
 }
 ~VocalEditor() override {stopTimer();liberty::ui::attachProMenus(*this,nullptr);setLookAndFeel(nullptr);input.setLookAndFeel(nullptr);output.setLookAndFeel(nullptr);for(auto& t:nav)t.setLookAndFeel(nullptr);easy.setLookAndFeel(nullptr);pro.setLookAndFeel(nullptr);for(auto& s:macros)s.setLookAndFeel(nullptr);}
 void resized() override {
  auto s=getLocalBounds().toFloat();
  const float sx=s.getWidth()/1504.f, sy=s.getHeight()/1011.f;
  auto bounds=[&](liberty::ui::Bounds b){return Rectangle<float>{b.x*sx,b.y*sy,b.w*sx,b.h*sy}.toNearestInt();};
  input.setBounds(bounds(liberty::ui::inputKnob));output.setBounds(bounds(liberty::ui::outputKnob));
  for(size_t i=0;i<nav.size();++i)nav[i].setBounds(bounds(liberty::ui::tabs[i]));
  easy.setBounds(bounds({1110,30,78,38}));pro.setBounds(bounds({1194,30,58,38}));language.setBounds(bounds(liberty::ui::languageBox));
  for(Component* p:pages())p->setBounds(bounds(liberty::ui::body));
  for(int i=0;i<8;++i){auto r=liberty::ui::macro(i);macros[(size_t)i].setBounds(bounds({r.x+63,r.y+28,116,118}));}
  settings.selectWidth(getWidth());
 }
 void paint(Graphics& real) override {
  real.saveState(); real.addTransform(AffineTransform::scale(getWidth()/1504.f,getHeight()/1011.f)); auto& g=real;
  g.fillAll(Colour(0xff13131f));g.setGradientFill(ColourGradient(Colour(0xff12131e),0.f,800.f,Colour(0xff211d31),1504.f,0.f,false));g.fillRect(0,0,1504,1011);
  panel(g,{0,0,1504,99},0xff1b192a,0);g.setGradientFill(ColourGradient(Colour(0xff14141f),0.f,50.f,Colour(0xff211d32),1504.f,50.f,false));g.fillRect(1,1,1502,97);
  text(g,"LIBERTY MUSIC SOFTWARE",{106,17,700,25},14,0xffb7b2c9,true);
  text(g,"LIBERTY VOCAL STUDIO",{106,40,700,42},35,0xfff2ecff,true);
  Path logo; for(int i=0;i<6;++i){float a=MathConstants<float>::pi/3.f*i-MathConstants<float>::halfPi;float x=58+28*std::cos(a),y=50+28*std::sin(a);if(i==0)logo.startNewSubPath(x,y);else logo.lineTo(x,y);}logo.closeSubPath();g.setColour(Colour(0xffb58af6));g.strokePath(logo,PathStrokeType(2.f));Path wave;wave.startNewSubPath(40,55);wave.lineTo(47,55);wave.lineTo(52,39);wave.lineTo(59,64);wave.lineTo(65,35);wave.lineTo(70,55);wave.lineTo(76,55);g.strokePath(wave,PathStrokeType(2.f));
  text(g,"ONE PLUGIN / 200 VOCAL CHAINS",{820,25,278,40},14,0xffb7b2c9,true);
  panel(g,{0,100,1504,66},0xff171724,0);
  text(g,"VOCAL MULTI-EFFECTS",{1235,111,240,45},15,0xff82e8c5,true);
  // Selected tab indicator is drawn by the shared professional menu look.
  panel(g,{26,182,1444,85},0xff232238,14);
  panel(g,{148,194,proMode?759.f:926.f,60},0xff131420,10);
  g.setColour(Colour(0xff645081));g.drawRoundedRectangle(Rectangle<float>{148,194,proMode?759.f:926.f,60},10.f,1.3f);
  panel(g,{161,205,42,38},0xff29243e,8);g.setColour(Colour(0xffb58af6));for(int i=0;i<5;++i){const float h=8.f+float((i*7)%17);g.drawLine(169.f+i*6.f,224.f-h*.5f,169.f+i*6.f,224.f+h*.5f,2.f);}
  text(g,proc.userPresets.activeName().isNotEmpty()?"USER CHAIN":proc.loadedPreset.load()>=0?"FACTORY CHAIN":"STARTING POINT",{217,199,650,20},13,0xffb58af6,true);
  rawText(g,proc.loadedPreset.load()<0&&proc.userPresets.activeName().isEmpty()?tr("Studio Starting Point"):proc.loadedName(),{217,218,650,30},25,0xfff3efff,true);
  text(g,"Factory browser",{42,206,96,44},13,0xffaaa7bd,false);
  if(proMode)text(g,"PRO VIEW",{925,206,148,44},15,0xffaaa7bd,false);
  text(g,"PROCESSING MODE",{1085,191,230,25},13,0xffb7b2c9,true);
  panel(g,{1085,216,91,31},0xff302644,6);text(g,proc.getLatencySamples()>0?"Studio":"Record",{1090,217,88,29},14,0xfff3efff,true);
  text(g,"Pitch page",{1182,217,132,29},14,0xffaaa7bd,false);
  text(g,"REPORTED LATENCY",{1322,191,142,24},12,0xffb7b2c9,true);
  text(g,String(proc.getLatencySamples())+tr(" samples"),{1322,214,142,22},17,0xff82e8c5,true);text(g,String(1000.*proc.getLatencySamples()/std::max(1.,proc.analyzerRate.load()),2)+" ms (ref.)",{1322,235,142,19},12,0xffaaa7bd,false);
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

   centered(g,names[i],{x,y+146,242,35},20,0xfff2effa);
   centered(g,description[i],{x,y+183,242,24},16,0xffb7b2c9);
   centered(g,String(int(std::round(macros[(size_t)i].getValue()*100)))+tr("% / enable effect"),{x,y+215,242,22},14,colors[i]);
  }
  panel(g,{1090,281,380,662},0xff191a28,15);
  text(g,"02   SIGNAL MONITOR",{1112,299,340,22},14,0xffb8b3cb,true);
  text(g,"Input / Output",{1112,321,340,42},30,0xfff2effa,true);
  meter(g,"Input Peak",proc.inputPeak.load(),390);
  meter(g,"Output Peak",proc.outputPeak.load(),448);text(g,"Comp Reduction",{1112,507,205,26},15,0xffaaa7bd,true);float gr=proc.compReduction.load();text(g,String(gr,1)+" dB",{1340,507,108,26},15,0xfff1b67c,false);for(int i=0;i<20;++i){g.setColour(Colour(i<jlimit(0,20,int(gr/24.f*20))?0xfff1b67c:0xff303446));g.fillRect(1112.f+i*16.8f,537.f,14.f,10.f);}
  panel(g,{1104,560,352,246},0xff202034,9);
  text(g,proc.detectedHz.load()>0?tr("Pitch ")+String(proc.detectedHz.load(),1)+" Hz":tr("Pitch analysis / no voiced signal"),rect(liberty::ui::pitchStatus),15,0xffb58af6,true);
  text(g,"INPUT GAIN",rect(liberty::ui::inputLabel),15,0xff70d9f0,true);
  text(g,"OUTPUT GAIN",rect(liberty::ui::outputLabel),15,0xfff69ac6,true);
  }
  panel(g,{0,958,1504,53},0xff11131e,0);
  text(g,"LIBERTY MUSIC SOFTWARE",{26,959,350,49},14,0xffb8b3cb,true); centered(g,"One Plugin. 200 Vocal Chains. Find Your Sound.",{370,959,764,49},15,0xffb8b3cb); text(g,String("VOCAL STUDIO / ")+JucePlugin_VersionString,{1280,959,220,49},14,0xffb8b3cb,true);
  real.restoreState();
 }
private:
 VocalProcessor& proc;
 liberty::ui::RotaryLook rotary;
 std::array<TextButton,7> nav;
 TextButton easy,pro;ComboBox language;bool french=true;
 liberty::ui::PresetBrowser presets;
 liberty::ui::RackPage rack;
 liberty::ui::EqPage eq;
 dsp::FFT fft{11};dsp::WindowingFunction<float> window{2048,dsp::WindowingFunction<float>::hann};std::array<float,4096> fftData{};
 liberty::ui::SpacePage space;
 liberty::ui::SettingsPage settings;liberty::ui::PitchPage pitch;
 int currentPage=0;
 bool proMode=false;
 std::array<Component*,6> pages(){return {&presets,&rack,&eq,&space,&settings,&pitch};}
 static void style(TextButton& b){b.setColour(TextButton::buttonColourId,Colour(0xff191827));b.setColour(TextButton::buttonOnColourId,Colour(0xff302644));b.setColour(TextButton::textColourOffId,Colour(0xffb7b2c9));b.setColour(TextButton::textColourOnId,Colour(0xfff2ecff));}
 void setMode(bool enabled){proMode=enabled;easy.setToggleState(!enabled,dontSendNotification);pro.setToggleState(enabled,dontSendNotification);for(size_t i=0;i<nav.size();++i)nav[i].setVisible(enabled||i<2);setPage(currentPage);}
 void setPage(int selected){currentPage=liberty::ui::pageForMode(selected,proMode);for(size_t i=0;i<nav.size();++i)nav[i].setToggleState(int(i)==currentPage,dontSendNotification);auto p=pages();for(size_t i=0;i<p.size();++i)p[i]->setVisible(currentPage==int(i+1));input.setVisible(currentPage==0);output.setVisible(currentPage==0);for(auto& s:macros)s.setVisible(currentPage==0);repaint();}
 String tr(const String& s)const{return liberty::ui::translated(s,french);}
 static Rectangle<float> rect(liberty::ui::Bounds b){return {float(b.x),float(b.y),float(b.w),float(b.h)};}
 void applyLanguage(){
  french=proc.frenchUi.load();language.setSelectedId(french?1:2,dontSendNotification);
  const char* labels[]={"Home","Presets","FX Rack","Vocal EQ","Space & Width","Settings","Vocal Pitch"};
  for(size_t i=0;i<nav.size();++i)nav[i].setButtonText(tr(labels[i]));
  easy.setButtonText(tr("Easy"));pro.setButtonText(tr("Pro"));
  input.setName(tr("Input gain"));output.setName(tr("Output gain"));input.setTooltip(tr("Input gain (dB)"));output.setTooltip(tr("Output gain (dB)"));
  const char* names[]={"BODY","CLARITY","PRESENCE","DYNAMICS","COLOR","AIR","WIDTH","SPACE"};
  for(size_t i=0;i<macros.size();++i){macros[i].setName(tr(names[i]));macros[i].setTooltip(tr(names[i]));}
  presets.setFrench(french);rack.setFrench(french);eq.setFrench(french);space.setFrench(french);settings.setFrench(french);pitch.setFrench(french);repaint();
 }
 void resetGains(){for(const char* id:{"input","output"})if(auto* p=proc.state.getParameter(id)){p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(0.f));p->endChangeGesture();}}
 std::array<Slider,8> macros;
 std::array<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>,8> macroAttachments;
 Slider input,output;
 std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment> a,b;
 std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment> levelMatchAttachment;
 void timerCallback() override {if(french!=proc.frenchUi.load())applyLanguage();presets.setLoaded(proc.loadedPreset.load());repaint(0,0,getWidth(),int(getHeight()*267.f/1011.f)+1);if(currentPage==0)repaint();if(currentPage==5)settings.refreshProcessing(proc.getLatencySamples(),proc.analyzerRate.load(),proc.requestedProcessing()!=0,proc.activeStudio());if(currentPage==4)space.repaint();if(currentPage==6)pitch.refresh(proc.getLatencySamples(),proc.activeStudio());if(currentPage==3){eq.refresh(proc.analyzerRate.load());std::array<float,2048> frame{};if(proc.spectrum.read(frame)){fftData.fill(0.f);for(size_t i=0;i<frame.size();++i)fftData[i]=frame[i];window.multiplyWithWindowingTable(fftData.data(),2048);fft.performFrequencyOnlyForwardTransform(fftData.data());eq.updateSpectrum(fftData.data(),proc.analyzerRate.load());}}}
 static void setup(Slider& s,Colour c) {
  s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag); s.setTextBoxStyle(Slider::TextBoxBelow,false,80,20);
  s.setColour(Slider::rotarySliderFillColourId,c); s.setColour(Slider::textBoxTextColourId,c);
  s.setColour(Slider::textBoxOutlineColourId,Colours::transparentBlack); s.setTextValueSuffix(" dB");
  s.setDoubleClickReturnValue(true,0.0);
 }
 void panel(Graphics& g,Rectangle<float> r,unsigned c,float radius) {
  g.setColour(Colour(c)); g.fillRoundedRectangle(r,radius); g.setColour(Colour(0xff333347)); g.drawRoundedRectangle(r.reduced(.5f),radius,1);
 }
 void text(Graphics& g,const String& s,Rectangle<float> r,float size,unsigned c,bool bold){rawText(g,tr(s),r,size,c,bold);}
 static void rawText(Graphics& g,const String& s,Rectangle<float> r,float size,unsigned c,bool bold) {
  g.setColour(Colour(c)); g.setFont(Font(FontOptions(size,bold?Font::bold:Font::plain))); g.drawFittedText(s,r.toNearestInt(),Justification::centredLeft,1);
 }
 void centered(Graphics& g,const String& s,Rectangle<float> r,float size,unsigned c) {
  g.setColour(Colour(c)); g.setFont(Font(FontOptions(size,Font::bold))); g.drawFittedText(tr(s),r.toNearestInt(),Justification::centred,1);
 }
 void meter(Graphics& g,const String& name,float value,float y) {
  auto db=Decibels::gainToDecibels(value,-60.f); text(g,name,{1112,y,185,26},16,0xfff2effa,true);
  text(g,String(db,1)+" dB",{1340,y,108,26},15,0xffb8b3cb,false);
  for(int i=0;i<20;++i) { g.setColour(Colour(i < jlimit(0,20,int((db+60.f)/60.f*20.f)) ? (i>=18?0xfff9a768:0xff7be5bc):0xff303446)); g.fillRect(1112.f+i*16.8f,y+31,14.f,10.f); }
 }
};
AudioProcessorEditor* VocalProcessor::createEditor(){ return new VocalEditor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new VocalProcessor(); }

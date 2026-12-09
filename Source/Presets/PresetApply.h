#pragma once
#include "FactoryBank.h"
#include <juce_audio_utils/juce_audio_utils.h>
namespace liberty::presets {
inline bool preserve(std::string_view id){return id=="pitch_studio"||id=="pitch_formants_qa"||id=="pitch_midi_target"||id=="pitch_root"||id=="pitch_scale"||id=="pitch_tuning";}
inline bool apply(juce::AudioProcessor& p,const Chain& chain){
 // Validate all overrides before changing state. Must be called off the audio thread.
 for(const auto& s:chain.settings){bool found=false;for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&q->getParameterID()==juce::String(s.id.data(),s.id.size())){const auto range=q->getNormalisableRange();if(!std::isfinite(s.value)||s.value<range.start||s.value>range.end||preserve(s.id))return false;found=true;break;}if(!found)return false;}
 for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw)){
  auto id=q->getParameterID().toStdString();if(preserve(id))continue;float value=q->getDefaultValue();
  for(auto& s:chain.settings)if(id==s.id){value=q->convertTo0to1(s.value);break;}
  q->beginChangeGesture();q->setValueNotifyingHost(value);q->endChangeGesture();
 }return true;
}
}

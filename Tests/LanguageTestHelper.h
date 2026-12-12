#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
inline juce::ComboBox* languageSelector(juce::Component& editor){
 for(int i=0;i<editor.getNumChildComponents();++i)if(auto* c=dynamic_cast<juce::ComboBox*>(editor.getChildComponent(i));c&&c->getComponentID()=="ui-language")return c;
 return nullptr;
}
inline bool selectEnglish(juce::Component& editor){if(auto* c=languageSelector(editor)){c->setSelectedId(2,juce::sendNotificationSync);return c->getSelectedId()==2;}return false;}

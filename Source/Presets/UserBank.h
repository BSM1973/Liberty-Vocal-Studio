#pragma once
#include "PresetApply.h"
#include <set>
#include <cstdlib>
namespace liberty::presets {
// Message-thread user snapshot API. Normalized values and explicit schema.
class UserBank {
public:
 struct Entry {juce::String id,name;std::vector<std::pair<juce::String,float>> values;};
private:
 std::vector<Entry> entries;
 static juce::RangedAudioParameter* parameter(juce::AudioProcessor& p,const juce::String& id){for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&q->getParameterID()==id)return q;return nullptr;}
 static bool valid(const Entry& e,juce::AudioProcessor& p){if(e.id.isEmpty()||e.id.length()>128||e.name.trim().isEmpty()||e.name.length()>96||e.values.empty()||e.values.size()>256)return false;std::set<juce::String> seen;size_t expected=0;for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&!preserve(q->getParameterID().toStdString()))++expected;if(e.values.size()!=expected)return false;for(auto& [id,v]:e.values)if(!parameter(p,id)||preserve(id.toStdString())||!std::isfinite(v)||v<0||v>1||!seen.insert(id).second)return false;return true;}
public:
 const auto& all()const{return entries;}
 bool save(juce::AudioProcessor& p,juce::String name){name=name.trim();if(entries.size()>=256||name.isEmpty()||name.length()>96)return false;Entry e{juce::Uuid().toString(),name,{}};for(auto* raw:p.getParameters())if(auto* q=dynamic_cast<juce::RangedAudioParameter*>(raw);q&&!preserve(q->getParameterID().toStdString()))e.values.push_back({q->getParameterID(),q->getValue()});if(!valid(e,p))return false;entries.push_back(std::move(e));return true;}
 bool recall(juce::AudioProcessor& p,size_t index)const{if(index>=entries.size()||!valid(entries[index],p))return false;for(auto& [id,v]:entries[index].values){auto* q=parameter(p,id);q->beginChangeGesture();q->setValueNotifyingHost(v);q->endChangeGesture();}return true;}
 bool erase(size_t index){if(index>=entries.size())return false;entries.erase(entries.begin()+index);return true;}
 juce::ValueTree serialize()const{juce::ValueTree root("LibertyUserPresets");root.setProperty("schema",1,nullptr);for(auto& e:entries){juce::ValueTree node("Preset");node.setProperty("id",e.id,nullptr);node.setProperty("name",e.name,nullptr);for(auto& [id,v]:e.values){juce::ValueTree value("Param");value.setProperty("id",id,nullptr);value.setProperty("value",v,nullptr);node.addChild(value,-1,nullptr);}root.addChild(node,-1,nullptr);}return root;}
 bool restore(const juce::ValueTree& root,juce::AudioProcessor& p){if(!root.hasType("LibertyUserPresets")||int(root.getProperty("schema",0))!=1||root.getNumChildren()>256)return false;std::vector<Entry> candidate;std::set<juce::String> ids;for(int i=0;i<root.getNumChildren();++i){auto n=root.getChild(i);if(!n.hasType("Preset")||n.getNumChildren()>256)return false;Entry e{n.getProperty("id").toString(),n.getProperty("name").toString(),{}};for(int j=0;j<n.getNumChildren();++j){auto v=n.getChild(j);if(!v.hasType("Param")||!v.hasProperty("value"))return false;auto text=v.getProperty("value").toString();auto utf=text.toStdString();char* end=nullptr;float parsed=std::strtof(utf.c_str(),&end);if(end==utf.c_str()||*end!='\0'||!std::isfinite(parsed))return false;e.values.push_back({v.getProperty("id").toString(),parsed});}// Schema 1 banks from v1.0.0 have no optional level-match parameter.
 if(parameter(p,"level_match")&&std::none_of(e.values.begin(),e.values.end(),[](const auto& v){return v.first=="level_match";}))e.values.push_back({"level_match",0.f});
 if(!valid(e,p)||!ids.insert(e.id).second)return false;candidate.push_back(std::move(e));}entries=std::move(candidate);return true;}
};
}

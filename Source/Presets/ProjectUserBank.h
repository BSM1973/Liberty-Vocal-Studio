#pragma once
#include "UserBank.h"
#include "UserBankFile.h"
#include <mutex>
namespace liberty::presets {
// UI and host-state access only. No mutex or allocation in processBlock.
class ProjectUserBank {
 mutable std::mutex mutex;UserBank bank;juce::String activeId;
public:
 using Item=std::pair<juce::String,juce::String>;
 std::vector<Item> items()const{std::scoped_lock lock(mutex);std::vector<Item> v;for(auto& e:bank.all())v.emplace_back(e.id,e.name);return v;}
 bool save(juce::AudioProcessor& p,const juce::String& name){std::scoped_lock lock(mutex);return bank.save(p,name);}
 bool recall(juce::AudioProcessor& p,const juce::String& id){UserBank copy;{std::scoped_lock lock(mutex);copy=bank;}for(size_t i=0;i<copy.all().size();++i)if(copy.all()[i].id==id){if(!copy.recall(p,i))return false;std::scoped_lock lock(mutex);activeId=id;return true;}return false;}
 bool erase(const juce::String& id){std::scoped_lock lock(mutex);for(size_t i=0;i<bank.all().size();++i)if(bank.all()[i].id==id){if(activeId==id)activeId={};return bank.erase(i);}return false;}
 juce::Result exportFile(const juce::File& destination)const{UserBank copy;{std::scoped_lock lock(mutex);copy=bank;}return UserBankFile::exportBank(copy,destination);}
 juce::Result importFile(juce::AudioProcessor& p,const juce::File& source){UserBank candidate;auto result=UserBankFile::importBank(candidate,p,source);if(result.failed())return result;std::scoped_lock lock(mutex);bank=std::move(candidate);activeId=juce::String();return result;}
 void clearActive(){std::scoped_lock lock(mutex);activeId={};}
 juce::String activeName()const{std::scoped_lock lock(mutex);for(auto& e:bank.all())if(e.id==activeId)return e.name;return {};}
 juce::ValueTree snapshot()const{std::scoped_lock lock(mutex);auto root=bank.serialize();root.setProperty("activeId",activeId,nullptr);return root;}
 bool restore(juce::ValueTree root,juce::AudioProcessor& p){UserBank candidate;if(root.isValid()&&!candidate.restore(root,p))return false;juce::String id=root.isValid()?root.getProperty("activeId").toString():juce::String();if(std::none_of(candidate.all().begin(),candidate.all().end(),[&](auto& e){return e.id==id;}))id={};std::scoped_lock lock(mutex);bank=std::move(candidate);activeId=id;return true;}
};
}
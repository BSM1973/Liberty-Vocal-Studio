#pragma once
#include "FactoryBank.h"
#include <mutex>
namespace liberty::presets {
class LibraryHistory {
 mutable std::mutex mutex;
 std::vector<std::string> favorites,recent;
 static bool has(const std::vector<std::string>& v,std::string_view id){return std::find(v.begin(),v.end(),id)!=v.end();}
public:
 struct Snapshot {std::vector<std::string> favorites,recent;};
 Snapshot snapshot()const{std::scoped_lock lock(mutex);return {favorites,recent};}
 bool toggle(std::string id){std::scoped_lock lock(mutex);auto i=std::find(favorites.begin(),favorites.end(),id);if(i!=favorites.end()){favorites.erase(i);return false;}favorites.push_back(std::move(id));return true;}
 void record(std::string id){std::scoped_lock lock(mutex);recent.erase(std::remove(recent.begin(),recent.end(),id),recent.end());recent.insert(recent.begin(),std::move(id));if(recent.size()>30)recent.resize(30);}
 void restore(Snapshot input,const std::vector<Chain>& bank){std::scoped_lock lock(mutex);favorites.clear();recent.clear();auto valid=[&](std::string_view id){return std::any_of(bank.begin(),bank.end(),[&](auto& p){return p.id==id;});};for(auto& id:input.favorites)if(valid(id)&&!has(favorites,id))favorites.push_back(id);for(auto& id:input.recent)if(recent.size()<30&&valid(id)&&!has(recent,id))recent.push_back(id);}
};
}
#include "Presets/FactoryBank.h"
#include <set>
#include <iostream>
using namespace liberty::presets;
int main(){auto bank=makeBank();if(bank.size()!=200||makeBank(false).size()!=16)return 1;std::set<std::string> ids,names,signatures;for(auto& x:bank){if(!ids.insert(x.id).second||!names.insert(x.name).second||x.settings.empty())return 2;std::set<std::string_view> params;std::string signature;for(auto& s:x.settings){if(!std::isfinite(s.value)||!params.insert(s.id).second)return 3;signature+=std::string(s.id)+":"+std::to_string(s.value)+";";}if(!signatures.insert(signature).second)return 4;}for(auto& p:profiles)if(std::count_if(bank.begin(),bank.end(),[&](auto& x){return x.genre==p.genre;})!=p.count)return 5;std::cout<<"200 distinct candidate chains / 16 genres\n";return 0;}
#pragma once
#include "FactoryBank.h"
#include <cctype>
namespace liberty::presets {
inline std::string fold(std::string_view s){std::string t(s);for(auto& c:t)c=char(std::tolower(static_cast<unsigned char>(c)));return t;}
struct Filter {std::string search,genre,role,character;int intensity=0;};
inline bool matches(const Chain& p,const Filter& f){
 if(!f.genre.empty()&&p.genre!=f.genre)return false;
 if(!f.role.empty()&&p.role!=f.role)return false;
 if(!f.character.empty()&&p.character!=f.character)return false;
 if(f.intensity&&f.intensity!=p.intensity)return false;
 auto hay=fold(p.name+" "+std::string(p.genre)+" "+std::string(p.role)+" "+std::string(p.character)+" "+p.id);
 auto text=fold(f.search);size_t start=0;
 while(start<text.size()){start=text.find_first_not_of(" \t\r\n",start);if(start==std::string::npos)break;auto end=text.find_first_of(" \t\r\n",start);if(hay.find(text.substr(start,end==std::string::npos?end:end-start))==std::string::npos)return false;if(end==std::string::npos)break;start=end;}
 return true;
}
inline std::vector<int> find(const std::vector<Chain>& bank,const Filter& f){std::vector<int> out;for(size_t i=0;i<bank.size();++i)if(matches(bank[i],f))out.push_back(int(i));return out;}
}
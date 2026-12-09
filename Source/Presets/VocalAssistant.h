#pragma once
#include "FactoryBank.h"
namespace liberty::presets {
struct VocalRequest {std::string_view genre,role,character;int intensity=0;};
struct Match {int index,score;bool genreMatch,roleMatch,characterMatch,intensityMatch;};
inline std::vector<Match> recommend(const std::vector<Chain>& bank,const VocalRequest& r,size_t count=5){
 std::vector<Match> out;out.reserve(bank.size());
 for(size_t i=0;i<bank.size();++i){const auto& p=bank[i];bool g=!r.genre.empty()&&r.genre==p.genre,role=!r.role.empty()&&r.role==p.role,c=!r.character.empty()&&r.character==p.character,in=r.intensity>0&&p.intensity==r.intensity;
 int score=(g?40:0)+(role?25:0)+(c?20:0)+(r.intensity>0?std::max(0,15-5*std::abs(p.intensity-r.intensity)):0);
 out.push_back({int(i),score,g,role,c,in});}
 std::stable_sort(out.begin(),out.end(),[](auto& a,auto& b){return a.score>b.score;});if(out.size()>count)out.resize(count);return out;
}
}
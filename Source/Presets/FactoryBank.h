#pragma once
#include <array>
#include "FactoryOutputCalibration.h"
#include <string_view>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
namespace liberty::presets {
struct Setting {std::string_view id;float value;};
struct Chain {std::string id,name;std::string_view genre,role,character;int intensity;std::vector<Setting> settings;};
struct Profile {std::string_view genre,name;int count;float hp,low,mid,air,ratio,threshold,drive,reverb,decay,delay;int comp,sat,verb,echo;};
inline constexpr std::array<Profile,16> profiles{{
 {"Trap","Midnight Trap",20,90,-2,3,3,6,-24,8,12,1.8,18,5,4,2,2},
 {"Hip-Hop","Front Row Rap",20,75,1,3,1,5,-23,6,6,.7,8,2,2,0,3},
 {"Drill","Dark Drill",10,95,-3,2,1,7,-24,10,9,1.2,15,5,4,3,2},
 {"R&B","Silk R&B",15,65,2,-1,3,3,-19,4,15,2.1,10,1,0,2,1},
 {"Pop","Radio Pop",20,85,-1,2,4,4,-21,3,12,1.5,12,0,2,2,1},
 {"Rock","Stage Rock",15,75,1,3,1,5,-22,9,9,1.1,8,2,3,1,3},
 {"Metal","Heavy Vocal",15,100,-3,4,1,7,-25,12,6,.8,4,3,5,0,0},
 {"EDM","Neon EDM",15,95,-2,3,4,5,-22,5,18,2.4,22,5,4,4,2},
 {"Soul / Gospel","Golden Soul",10,60,2,1,2,3,-18,4,18,2.6,6,1,0,4,1},
 {"Jazz","Velvet Jazz",10,55,1,-1,1,2,-16,2,9,1.1,0,1,0,1,0},
 {"Acoustic / Folk","Wood & Air",10,65,0,1,2,2,-18,2,10,1.3,0,0,1,0,0},
 {"Reggae / Dancehall","Island Echo",10,80,1,2,2,4,-21,5,12,1.7,23,3,1,3,5},
 {"Latin / Reggaeton","Latin Glow",10,90,-1,3,3,5,-22,5,11,1.4,16,5,2,2,2},
 {"Cinematic / Ambient","Wide Horizon",10,70,-1,0,3,3,-20,3,28,4.0,24,1,0,5,4},
 {"Spoken Word","Close Narrator",5,80,1,2,1,3,-19,2,0,.7,0,0,2,0,0},
 {"Creative / Experimental","Spectral Voice",5,110,-3,4,4,6,-24,12,24,3.0,30,4,5,7,4}
}};
inline Chain makeChain(int genre,int variant){
 const auto& p=profiles.at(size_t(genre));
 static constexpr std::array<std::string_view,20> names{"Signature","Close","Warm","Bright","Punch","Smooth","Airy","Dense","Dry","Space","Wide","Intimate","Presence","Soft","Forward","Tape","Plate","Echo","Focus","Night"};
 static constexpr std::array<std::string_view,5> roles{"Lead","Backing","Lead","Lead","Ad-lib"};
 static constexpr std::array<std::string_view,5> characters{"Balanced","Warm","Clear","Punchy","Spacious"};
 float v=float(variant),tone=float(variant%5)-2.f,space=float(variant/5),dynamic=float(variant%4);
 Chain x{"LVS-"+std::to_string(genre+1)+"-"+std::to_string(variant+1),std::string(p.name)+" - "+std::string(names.at(size_t(variant))),p.genre,roles[size_t(variant%5)],characters[size_t(variant%5)],1+variant%5,{}};
 // Explicit real DSP parameters in native units; no random generation.
 // Factory chains preserve requested Record/Studio and key/scale settings.
 const bool spoken=genre==14;
 size_t bankIndex=size_t(variant);for(int g=0;g<genre;++g)bankIndex+=size_t(profiles[size_t(g)].count);
 x.settings={{"input",0},{"output",calibratedOutputDb.at(bankIndex)},{"eq_enabled",1},{"eq_hp",p.hp+2*v},{"eq_low",p.low+.35f*tone},{"eq_lowmid",-1.f-.4f*dynamic},{"eq_highmid",p.mid+.4f*tone},{"eq_air",p.air+.35f*tone},{"compressor_enabled",1},{"compressor_model",float(p.comp)},{"compressor_threshold",p.threshold-.5f*dynamic},{"compressor_ratio",p.ratio+.25f*dynamic},{"compressor_attack",4.f+dynamic*3},{"compressor_release",65.f+8*v},{"deesser_enabled",1},{"deesser_threshold",-25.f-tone},{"deesser_reduction",5.f+dynamic},{"saturation_enabled",1},{"saturation_model",float(p.sat)},{"saturation_drive",p.drive+.5f*v},{"saturation_mix",18.f+3*v},{"saturation_output",-2},{"reverb_enabled",!spoken&&variant!=8?1.f:0.f},{"reverb_model",float(p.verb)},{"reverb_mix",spoken?0.f:p.reverb+space*2},{"reverb_decay",p.decay+.1f*dynamic},{"delay_enabled",p.delay>0&&variant!=8?1.f:0.f},{"delay_model",float(p.echo)},{"delay_time",100.f+18*v},{"delay_mix",p.delay+space},{"delay_feedback",18.f+dynamic*4},{"doubler_enabled",!spoken&&variant%5==4?1.f:0.f},{"doubler_mix",12.f+v},{"chorus_enabled",!spoken&&variant%7==6?1.f:0.f},{"chorus_mix",10.f+v},{"macro_body",.5f},{"macro_clarity",.5f},{"macro_presence",.5f},{"macro_dynamics",.5f},{"macro_color",.5f},{"macro_air",.5f},{"macro_width",.5f},{"macro_space",.5f}};
 return x;
}
inline std::vector<Chain> makeBank(bool full=true){std::vector<Chain> bank;bank.reserve(full?200:16);for(int g=0;g<int(profiles.size());++g)for(int v=0;v<(full?profiles[size_t(g)].count:1);++v)bank.push_back(makeChain(g,v));return bank;}
}

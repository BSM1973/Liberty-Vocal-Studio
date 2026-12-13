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
 Chain x{"LVS-"+std::to_string(genre+1)+"-"+std::to_string(variant+1),std::string(p.name)+" - "+std::string(names.at(size_t(variant))),p.genre,roles[size_t(variant%5)],characters[size_t(variant%5)],1+variant%5,{}};
 // Different production intentions, not small arithmetic increments.
 // Preserve host parameter IDs, bank IDs and protected pitch key/mode.
 size_t bankIndex=size_t(variant);for(int g=0;g<genre;++g)bankIndex+=size_t(profiles[size_t(g)].count);
 const bool spoken=genre==14;
 const bool acoustic=genre==9||genre==10;
 x.settings={{"input",0},{"output",factoryOutputCorrectionDb.at(bankIndex)},{"level_match",1},
 {"eq_enabled",1},{"eq_hp",p.hp},{"eq_low",p.low},{"eq_lowmid",-1.5f},{"eq_mid",0},{"eq_highmid",p.mid},{"eq_high",0},{"eq_air",p.air},{"eq_lp",20000},
 {"compressor_enabled",1},{"compressor_model",float(p.comp)},{"compressor_threshold",p.threshold+4},{"compressor_ratio",std::max(1.6f,p.ratio-.75f)},{"compressor_attack",12},{"compressor_release",110},{"compressor_makeup",3},{"compressor_knee",8},
 {"deesser_enabled",1},{"deesser_frequency",6000},{"deesser_threshold",-25},{"deesser_reduction",4},{"deesser_release",65},
 {"saturation_enabled",!acoustic?1.f:0.f},{"saturation_model",float(p.sat)},{"saturation_drive",p.drive},{"saturation_mix",25},{"saturation_tone",0},{"saturation_output",0},
 {"reverb_enabled",!spoken?1.f:0.f},{"reverb_model",float(p.verb)},{"reverb_mix",spoken?0.f:p.reverb},{"reverb_decay",p.decay},{"reverb_predelay",24},{"reverb_size",50},{"reverb_width",90},{"reverb_duck",30},
 {"delay_enabled",0},{"delay_model",float(p.echo)},{"delay_time",180},{"delay_mix",0},{"delay_feedback",20},{"delay_duck",35},{"delay_width",95},
 {"doubler_enabled",0},{"doubler_mix",0},{"doubler_time",18},{"doubler_width",100},
 {"chorus_enabled",0},{"chorus_mix",0},{"chorus_rate",.8f},{"chorus_depth",3},{"chorus_width",100},
 {"macro_body",.5f},{"macro_clarity",.5f},{"macro_presence",.5f},{"macro_dynamics",.5f},{"macro_color",.5f},{"macro_air",.5f},{"macro_width",.5f},{"macro_space",.5f}};
 auto set=[&](std::string_view id,float value){for(auto& s:x.settings)if(s.id==id){s.value=value;return;}x.settings.push_back({id,value});};
 auto dry=[&]{set("reverb_enabled",0);set("reverb_mix",0);set("delay_enabled",0);set("delay_mix",0);set("doubler_enabled",0);set("doubler_mix",0);set("chorus_enabled",0);set("chorus_mix",0);};
 auto eq=[&](float hp,float low,float lm,float mid,float hm,float high,float air,float lp){set("eq_hp",hp);set("eq_low",low);set("eq_lowmid",lm);set("eq_mid",mid);set("eq_highmid",hm);set("eq_high",high);set("eq_air",air);set("eq_lp",lp);};
 auto comp=[&](int model,float threshold,float ratio,float attack,float release,float makeup,float knee){set("compressor_enabled",1);set("compressor_model",float(model));set("compressor_threshold",threshold);set("compressor_ratio",ratio);set("compressor_attack",attack);set("compressor_release",release);set("compressor_makeup",makeup);set("compressor_knee",knee);};
 auto sat=[&](int model,float drive,float mix,float tone){set("saturation_enabled",mix>0?1.f:0.f);set("saturation_model",float(model));set("saturation_drive",drive);set("saturation_mix",mix);set("saturation_tone",tone);set("saturation_output",0);};
 auto verb=[&](int model,float mix,float decay,float pre,float width){set("reverb_enabled",mix>0?1.f:0.f);set("reverb_model",float(model));set("reverb_mix",mix);set("reverb_decay",decay);set("reverb_predelay",pre);set("reverb_width",width);};
 auto echo=[&](int model,float ms,float mix,float feedback,float width){set("delay_enabled",mix>0?1.f:0.f);set("delay_model",float(model));set("delay_time",ms);set("delay_mix",mix);set("delay_feedback",feedback);set("delay_width",width);};
 auto doubleVoice=[&](float ms,float mix,float width){set("doubler_enabled",1);set("doubler_time",ms);set("doubler_mix",mix);set("doubler_width",width);};
 auto chorus=[&](float rate,float depth,float mix,float width){set("chorus_enabled",1);set("chorus_rate",rate);set("chorus_depth",depth);set("chorus_mix",mix);set("chorus_width",width);};
 // Explicit archetypes. Genre-specific EQ offsets and processor choices give each a context.
 const float hp=p.hp,low=p.low,mid=p.mid,air=p.air;
 switch(variant){
 case 0: // Signature: genre's baseline, a compact, mix-ready chain.
   if(!spoken&&p.delay>0)echo(p.echo,160,6,12,80);
   break;
 case 1: // Close: dry, intimate, strong low register, optical leveling.
   dry();eq(std::max(40.f,hp-25),low+2,1,-1,mid-2,-2,air-2,16000);comp(1,-23,2.4f,30,190,4,12);sat(0,4,18,-35);break;
 case 2: // Warm: darker vintage tone and softly saturated body.
   dry();eq(std::max(45.f,hp-15),low+3,2,-1,-2,-4,-3,10000);comp(4,-22,3,18,160,4,9);sat(1,12,45,-45);if(!spoken)verb(3,10,1.3f,15,65);break;
 case 3: // Bright: high definition, low-mid scoop and fast consonants.
   dry();eq(hp+35,low-2,-4,1,mid+3,4,air+3,20000);comp(0,-17,2,7,70,2,5);sat(2,3,10,40);set("deesser_frequency",8000);set("deesser_reduction",6);if(!spoken)verb(2,8,.8f,32,90);break;
 case 4: // Punch: fast FET, parallel color and short slap.
   dry();eq(hp,low,-2,2,mid+2,0,air,18500);comp(2,-24,5.5f,3,65,6,3);sat(4,10,40,20);if(!spoken)echo(3,75,18,8,105);break;
 case 5: // Smooth: slow leveling, restrained highs, room.
   dry();eq(hp-10,low+1,-1,-2,mid-2,-1,air-1,14500);comp(1,-20,1.8f,45,250,2,15);sat(0,3,12,-20);verb(1,17,1.6f,12,75);break;
 case 6: // Airy: open, delicate top and luminous stereo tail.
   dry();eq(hp+15,low-2,-3,-1,mid,3,air+5,20000);comp(0,-15,1.6f,22,125,1.5f,12);sat(0,2,0,0);set("deesser_threshold",-22);verb(2,26,2.5f,48,125);break;
 case 7: // Dense: compressed center, pronounced harmonic body.
   dry();eq(hp+10,low+1,2,2,mid+1,-1,air-1,15500);comp(5,-26,7,2,95,8,4);sat(3,13,48,-10);doubleVoice(12,15,55);break;
 case 8: // Dry: clean uncolored utility, no compressor or spatial returns.
   dry();eq(hp,0,0,0,0,0,0,20000);set("compressor_enabled",0);set("deesser_enabled",0);sat(0,0,0,0);break;
 case 9: // Space: long, clearly audible hall, stereo echoes kept separate.
   dry();eq(hp+5,low-1,-3,-1,mid-1,0,air+2,18000);comp(1,-17,2.2f,25,170,2,10);sat(0,3,10,0);verb(5,42,4.2f,55,145);echo(2,350,13,35,135);break;
 case 10: // Wide: large double, no long wash.
   dry();eq(hp+20,low-2,-3,0,mid,1,air+1,19000);comp(0,-19,2.5f,15,90,3,8);sat(2,5,20,0);doubleVoice(26,42,150);set("doubler_separation",12);set("doubler_mod",2);verb(1,8,.7f,25,100);break;
 case 11: // Intimate: whisper/detail, slow and soft.
   dry();eq(std::max(35.f,hp-30),low+2,-1,0,mid-3,-2,air+1,15000);comp(4,-26,2.5f,40,260,5,14);sat(0,5,22,-25);verb(0,5,.5f,5,50);break;
 case 12: // Presence: assertive upper mids and controlled transients.
   dry();eq(hp+30,low-3,-4,2,mid+4,2,air,17500);comp(3,-21,4,12,60,4,5);sat(2,8,30,35);set("deesser_frequency",6500);break;
 case 13: // Soft: low dynamic pressure, warm diffusion.
   dry();eq(hp-10,low+1,1,-2,mid-3,-3,air-2,13000);comp(1,-16,1.6f,55,320,1.5f,15);sat(0,2,0,0);verb(3,24,2.8f,14,100);break;
 case 14: // Forward: highly focused modern lead.
   dry();eq(hp+25,low-2,-3,3,mid+2,1,air+1,19000);comp(5,-25,6,5,75,7,6);sat(4,8,35,15);verb(0,5,.6f,30,75);break;
 case 15: // Tape: obvious tape color, band limitation and short echo.
   dry();eq(hp+20,low+1,2,1,mid-2,-3,-4,8500);comp(4,-22,3.8f,20,180,4,10);sat(1,18,65,-40);echo(5,120,24,30,80);set("delay_highcut",3500);break;
 case 16: // Plate: long bright plate tail, no delay.
   dry();eq(hp+10,low-1,-2,0,mid+1,2,air+3,20000);comp(0,-18,2.8f,15,115,3,8);sat(2,4,15,10);verb(2,40,3.2f,45,130);break;
 case 17: // Echo: rhythmically independent ping pong repeats.
   dry();eq(hp+20,low-1,-2,1,mid,0,air,17000);comp(2,-19,3,8,90,3,5);sat(3,7,25,0);echo(2,280,42,48,150);set("delay_duck",10);set("delay_highcut",4800);break;
 case 18: // Focus: telephone-style band-limited character.
   dry();eq(280,-9,-5,6,mid+4,-5,-8,6000);comp(3,-23,5,5,70,5,3);sat(5,15,45,30);break;
 case 19: // Night: modulated dark, spacious texture.
   dry();eq(hp+15,low+1,0,-1,mid-2,-4,-3,9500);comp(4,-20,3,28,220,4,10);sat(1,11,45,-35);chorus(.45f,5,25,140);verb(3,26,3.5f,35,130);break;
 }
 // Spoken word remains dry; the five creative slots are deliberately bold.
 if(spoken)dry();
 if(genre==15){
  static constexpr std::array<std::string_view,5> creativeNames{"Broken Radio","Ghost Double","Crushed Voice","Metallic Chorus","Cathedral Echo"};
  x.name=std::string(p.name)+" - "+std::string(creativeNames[size_t(variant)]);
  dry();
  switch(variant){
   case 0:eq(280,-10,-6,6,8,-6,-10,6000);comp(3,-22,5,4,80,5,3);sat(5,19,65,40);break;
   case 1:eq(100,-3,-2,-1,1,-2,0,13000);comp(1,-20,2.5f,25,170,3,10);sat(0,4,15,-15);doubleVoice(32,48,150);verb(3,12,2,40,130);break;
   case 2:eq(130,-3,2,4,5,-2,-2,11000);comp(5,-26,8,2,80,8,3);sat(5,22,70,0);break;
   case 3:eq(120,-4,-3,1,6,3,4,18000);comp(0,-16,2,15,90,2,8);sat(2,7,25,35);chorus(2.4f,7,46,150);break;
   case 4:eq(100,-3,-2,0,1,-1,2,16000);comp(1,-19,2,25,180,2,10);sat(1,5,20,-10);verb(7,43,6.5f,70,145);echo(4,380,15,45,135);break;
  }
 }
 // Genre voicings deliberately differ across the same archetype. The first
 // signature retains the published HP setting; creative presets stand alone.
 struct Voicing {float low,lm,mid,hm,high,air,lp,threshold,ratio,attack,release;int saturation;float tone;};
 static constexpr std::array<Voicing,15> voices{{
  {-2,-2, 0, 3, 1, 2,20000,-2, 1.0f,.65f,.85f,4, 25}, // Trap: tight, modern
  { 3, 1, 2,-2,-1,-1,15500, 1, 0.5f,.8f,1.0f,2,-15}, // Hip-hop: full, central
  {-4, 1, 3,-1,-4,-3,11500,-3, 1.5f,.55f,.7f,5,-45}, // Drill: dark, edgy
  { 2,-1,-3, 0, 2, 4,20000, 2,-.5f,1.6f,1.4f,0, 15}, // R&B: silk
  {-1,-4,-1, 4, 3, 3,20000, 0, 0.0f,1.0f,1.0f,2, 35}, // Pop: polished
  { 1, 3, 5, 2,-2,-3,14000,-1, 1.0f,.7f,.8f,3, 15}, // Rock: grain and mids
  {-5,-3, 4, 5,-1,-1,17000,-4, 2.0f,.4f,.55f,5,45}, // Metal: aggressive
  {-3,-5,-3, 1, 5, 5,20000,-2, 1.0f,.7f,.65f,4,60}, // EDM: glossy and wide
  { 5, 2,-1, 1,-2, 0,16500, 2,-.6f,1.8f,1.7f,0,-30}, // Soul: body
  { 1, 4,-4,-4,-3,-1,12000, 4,-1.0f,2.1f,2.1f,1,-45}, // Jazz: mellow
  {-1, 0,-2,-1, 1, 5,20000, 5,-1.0f,1.7f,1.5f,0,0}, // Folk: air, dynamics
  { 4,-3, 1,-3,-4,-4,10000, 0, 0.0f,1.2f,1.5f,1,-50}, // Reggae: rounded
  {-2,-1, 1, 5, 0, 1,18500,-1, 0.5f,.65f,.9f,2,20}, // Latin: presence
  {-4, 2,-5,-3, 4, 2,17500, 3,-.6f,1.5f,1.9f,0,-10}, // Ambient: diffuse
  { 2,-5, 4, 2,-1,-3,13500, 0, 0.2f,.85f,1.25f,2,-20} // Speech: intelligibility
 }};
 auto get=[&](std::string_view id){for(const auto& s:x.settings)if(s.id==id)return s.value;return 0.f;};
 if(genre<15){
  const auto& g=voices[size_t(genre)];
  set("eq_low",get("eq_low")+g.low);set("eq_lowmid",get("eq_lowmid")+g.lm);
  set("eq_mid",get("eq_mid")+g.mid);set("eq_highmid",get("eq_highmid")+g.hm);
  set("eq_high",get("eq_high")+g.high);set("eq_air",get("eq_air")+g.air);
  set("eq_lp",std::min(get("eq_lp"),g.lp));
  if(variant!=0){const float hpShift[]={0, -8,12, -16,5, -4,18,24,-20,-28,-12,-24,8,-2,10};set("eq_hp",get("eq_hp")+hpShift[genre]);}
  if(get("compressor_enabled")>.5f){set("compressor_threshold",std::clamp(get("compressor_threshold")+g.threshold,-60.f,0.f));set("compressor_ratio",std::clamp(get("compressor_ratio")+g.ratio,1.f,20.f));set("compressor_attack",std::clamp(get("compressor_attack")*g.attack,.1f,100.f));set("compressor_release",std::clamp(get("compressor_release")*g.release,5.f,500.f));}
  if(get("saturation_enabled")>.5f){if(variant!=15)set("saturation_model",float(g.saturation));set("saturation_tone",std::clamp(get("saturation_tone")*.6f+g.tone,-100.f,100.f));}
  if(get("delay_enabled")>.5f){const float times[]={.85f,.7f,.6f,1.15f,1.f,.8f,.55f,1.4f,1.1f,.9f,1.f,1.65f,.95f,1.8f,1.f};set("delay_time",std::clamp(get("delay_time")*times[genre],20.f,2000.f));}
  if(get("reverb_enabled")>.5f){const float widths[]={90,65,75,120,110,80,70,145,115,55,80,105,95,150,50};set("reverb_width",widths[genre]);}
 }
 // Jazz Warm: deliberately different from the dry optical Close chain.
 // A smoky, mid-forward tape sound with audible dark room reflections.
 if(genre==9&&variant==2){
  set("eq_hp",105);set("eq_low",2);set("eq_lowmid",3);set("eq_mid",5);
  set("eq_highmid",-5);set("eq_high",-5);set("eq_air",-5);set("eq_lp",7800);
  sat(1,15,55,-55);verb(3,22,1.8f,18,85);
 }
 // Bound all tone values to native ranges even for the brightest genre offsets.
 for(auto& s:x.settings){if(s.id=="eq_hp")s.value=std::clamp(s.value,20.f,300.f);else if(s.id=="eq_low"||s.id=="eq_lowmid"||s.id=="eq_mid"||s.id=="eq_highmid"||s.id=="eq_high"||s.id=="eq_air")s.value=std::clamp(s.value,-12.f,12.f);}
 return x;
}
inline std::vector<Chain> makeBank(bool full=true){std::vector<Chain> bank;bank.reserve(full?200:16);for(int g=0;g<int(profiles.size());++g)for(int v=0;v<(full?profiles[size_t(g)].count:1);++v)bank.push_back(makeChain(g,v));return bank;}
}

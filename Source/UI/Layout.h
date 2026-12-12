#pragma once
#include <array>
namespace liberty::ui {
struct Bounds { int x,y,w,h; constexpr bool overlaps(Bounds r) const {return x<r.x+r.w&&r.x<x+w&&y<r.y+r.h&&r.y<y+h;} constexpr bool inside(Bounds r) const {return x>=r.x&&y>=r.y&&x+w<=r.x+r.w&&y+h<=r.y+r.h;} };
inline constexpr Bounds canvas{0,0,1504,1011}, body{26,281,1444,662};
inline constexpr std::array<Bounds,7> tabs{{{26,100,117,65},{150,100,145,65},{295,100,143,65},{438,100,148,65},{586,100,194,65},{780,100,140,65},{920,100,175,65}}};
inline constexpr std::array<int,3> sizes{900,1200,1500};
constexpr int heightFor(int width){return (width*1011+752)/1504;}
constexpr int pageForMode(int page,bool pro){return (page>=0&&page<(pro?7:2))?page:0;}
constexpr Bounds macro(int i){return {48+253*(i%4),370+278*(i/4),242,263};}
inline constexpr Bounds pitchStatus{1118,568,324,28}, inputKnob{1140,612,125,122}, outputKnob{1296,612,125,122}, inputLabel{1130,745,145,35}, outputLabel{1286,745,145,35}, languageBox{1268,30,206,38};
}
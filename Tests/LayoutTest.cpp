#include "UI/Layout.h"
using namespace liberty::ui;
int main(){for(int i=0;i<8;++i)if(!macro(i).inside(body))return 1;for(auto tab:tabs)if(!tab.inside(canvas))return 2;if(!inputKnob.inside(body)||!outputKnob.inside(body))return 3;for(int s:sizes)if(heightFor(s)<600||heightFor(s)>1011)return 4;for(int p=0;p<6;++p){if(pageForMode(p,true)!=p||pageForMode(p,false)!=(p<2?p:0))return 5;}return 0;}
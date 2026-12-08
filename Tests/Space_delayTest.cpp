#include "DSP/Space_delay.h"
#include <iostream>
using namespace liberty::space::delay;
int main(){float params[]={250.0f,30.0f,120.0f,7000.0f,100.0f,50.0f,20.0f};params[0]=60;
for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512})for(int ch:{1,2})for(int mode=0;mode<6;++mode){Kernel k;k.prepare(sr);k.setModel(mode);k.configure(params);double energy=0;int samples=int(sr*.35);for(int pos=0;pos<samples;pos+=n){k.configure(params);for(int i=pos;i<std::min(pos+n,samples);++i){float x[2]{i==0?.25f:0.f,i==0?.25f:0.f};k.process(x,ch);if(!std::isfinite(x[0])||!std::isfinite(x[1])||std::abs(x[0])>4.f||std::abs(x[1])>4.f)return 1;if(i==0&&std::abs(x[0]-.25f)>1e-6f)return 2;if(i>0)energy+=x[0]*x[0]+(ch==2?x[1]*x[1]:0.f);}}if(energy<1e-10)return 3;}return 0;}
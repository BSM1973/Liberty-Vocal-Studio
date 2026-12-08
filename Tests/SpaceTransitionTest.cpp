#include "DSP/Space_delay.h"
#include "DSP/Space_reverb.h"
#include "DSP/SmoothSpaceModel.h"
#include <cmath>
using namespace liberty::space;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int block:{32,64,128,256,512})for(int ch:{1,2}){
 SmoothModel<delay::Kernel> d;SmoothModel<reverb::Kernel> r;d.prepare(sr);r.prepare(sr);
 float dp[]={40,30,120,7000,100,0,45,-30,18,5,180,25};float rp[]={24,1.25,45,72,48,80,0,40,-30,18,8,250,25};
 d.configure(dp);r.configure(rp);d.setModel(0);r.setModel(0);float prev=0;const int count=int(sr*.45);
 for(int pos=0;pos<count;pos+=block){d.setModel((pos/int(sr*.055))%6);r.setModel((pos/int(sr*.045))%8);
  for(int i=pos;i<std::min(pos+block,count);++i){float v=.2f*float(std::sin(2*pi*230*i/sr)),x[2]{v,v},y[2]{v,v};d.process(x,ch,std::abs(v));r.process(y,ch,std::abs(v));float out=x[0]+y[0]-v;if(!std::isfinite(out)||std::abs(out)>3||std::abs(out-prev)>.25f)return 1;prev=out;}
 }
 }return 0;}
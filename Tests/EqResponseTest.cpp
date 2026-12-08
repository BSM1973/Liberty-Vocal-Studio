#include "DSP/EqResponse.h"
#include <cmath>
using namespace liberty::dsp;
int main(){for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.}){std::array<float,8> p{75,0,0,0,0,0,0,20000};if(eqTargetDb(p,sr,1000,false)!=0)return 1;if(eqTargetDb(p,sr,20,true)>-10)return 2;p[3]=6;if(eqTargetDb(p,sr,950,true)<5.5)return 3;for(int i=0;i<200;++i)if(!std::isfinite(eqTargetDb(p,sr,20*std::pow(1000.f,float(i)/199),true)))return 4;}return 0;}
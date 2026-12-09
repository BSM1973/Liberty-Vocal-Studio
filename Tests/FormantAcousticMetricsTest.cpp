#include "DSP/AdaptiveFormantShift.h"
#include <iostream>
#include <vector>
#include <cmath>
using namespace liberty::pitch;
static double envelope(double f,int vowel){
 const double centers[3][3]={{730,1090,2440},{270,2290,3010},{300,870,2240}};
 const double widths[3]={100,140,200};double e=.012;
 for(int k=0;k<3;++k){double z=(f-centers[vowel][k])/widths[k];e+=(k==0?1.:k==1?.65:.4)/(1+z*z);}
 return e;
}
static double metric(const std::vector<float>& x,double sr,double f,int vowel){
 std::vector<double> measured,reference;int harmonics=std::min(24,int(3600/f));
 for(int h=1;h<=harmonics;++h){double re=0,im=0,step=6.28318530718*h*f/sr;
 for(size_t i=0;i<x.size();++i){double w=.5-.5*std::cos(6.28318530718*i/(x.size()-1));re+=x[i]*w*std::cos(step*i);im+=x[i]*w*std::sin(step*i);}
 measured.push_back(20*std::log10(std::max(1e-10,std::hypot(re,im))));reference.push_back(20*std::log10(envelope(h*f,vowel)/h));}
 double offset=0;for(size_t i=0;i<measured.size();++i)offset+=measured[i]-reference[i];offset/=measured.size();double e=0;for(size_t i=0;i<measured.size();++i)e+=std::pow(measured[i]-reference[i]-offset,2);return std::sqrt(e/measured.size());
}
int main(){std::cout<<"rate,vowel,f0,ratio,plain_envelope_rms_db,adaptive_envelope_rms_db,fallbacks\n";
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int vowel=0;vowel<3;++vowel)for(double f:{110.,220.,440.})for(float ratio:{.85f,1.15f}){
 GrainShift dry;AdaptiveFormantShift wet;dry.prepare(sr);wet.prepare(sr);dry.setFundamental(float(f));wet.setFundamental(float(f));dry.setRatio(ratio);wet.setRatio(ratio);std::vector<float> a,b;
 for(int i=0;i<int(sr*.85);++i){double v=0,t=i/sr;for(int h=1;h<=std::min(24,int(4000/f));++h)v+=.15*envelope(h*f,vowel)/h*std::sin(6.28318530718*h*f*t);float x[2]{float(v),float(v)},y[2]{float(v),float(v)};dry.process(x,2);wet.process(y,2);if(!std::isfinite(x[0])||!std::isfinite(y[0])||std::abs(y[0]-y[1])>1e-5)return 1;if(i>sr*.45&&i%4==0){a.push_back(x[0]);b.push_back(y[0]);}}
 double m0=metric(a,sr/4,f*ratio,vowel),m1=metric(b,sr/4,f*ratio,vowel);std::cout<<sr<<","<<vowel<<","<<f<<","<<ratio<<","<<m0<<","<<m1<<","<<wet.fallbackCount()<<"\n";if(!std::isfinite(m0)||!std::isfinite(m1)||wet.fallbackCount()!=0||!wet.ready())return 2;
 }return 0;}
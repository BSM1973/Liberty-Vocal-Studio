#pragma once
#include "SpaceCommon.h"
namespace liberty::space::delay {
class Kernel{
 double sr=48000;std::array<Line,2> lines;Ducker duck;std::array<float,2> low{},high{};float delay=250,fb=.3f,lc=0,hc=0,w=1,amount=.5f,mix=.2f;int model=0;
public:
 void prepare(double sampleRate){sr=sampleRate;for(auto& l:lines)l.prepare(sr,2.1);duck.prepare(sr);low={};high={};}
 float duckReductionDb() const noexcept {return duck.reductionDb();}
 void setModel(int m){model=std::clamp(m,0,5);}
 void configure(const float* p){delay=p[0];fb=p[1]*.01f;lc=float(std::exp(-2*pi*p[2]/sr));hc=float(std::exp(-2*pi*std::min(double(p[3]),sr*.45)/sr));w=p[4]*.01f;amount=p[5]*.01f;mix=p[6]*.01f;duck.configure(p[7],p[8],p[9],p[10],p[11]);}
 void process(float* x,int n,float detector=-1.f){if(n<1)return;float l=x[0],r=n==2?x[1]:l,m=(l+r)*.5f;float d=float(sr*.001*(model==3?std::min(delay,140.f):delay));
 float a=lines[0].read(d),b=lines[1].read(model==1?d*.77f:d);
 if(model==4){a=.6f*a+.25f*lines[0].read(d*.5f)+.15f*lines[0].read(d*.75f);b=.6f*b+.25f*lines[1].read(d*.75f)+.15f*lines[1].read(d*.375f);}
 float wet[2]{a,b};for(int c=0;c<2;++c){low[c]=(1-lc)*wet[c]+lc*low[c];float hp=wet[c]-low[c];float p=model==5?std::max(hc,.65f):hc;high[c]=(1-p)*hp+p*high[c];wet[c]=high[c];}
 a=wet[0];b=wet[1];float gain=model==3?std::min(fb,.22f):fb;
 lines[0].push((model==0||model==2?m:l)+gain*(model==2?b:a));lines[1].push((model==0?m:model==2?0.f:r)+gain*(model==2?a:b));
 if(model==0){a=b=(a+b)*.5f;}width(a,b,w);float dg=duck.process(detector>=0.f?detector:std::max(std::abs(l),std::abs(r)),amount);
 x[0]=l+mix*dg*(n==1?(a+b)*.5f:a);if(n==2)x[1]=r+mix*dg*b;}
};
}

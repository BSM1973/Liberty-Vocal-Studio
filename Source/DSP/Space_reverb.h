#pragma once
#include "SpaceCommon.h"
namespace liberty::space::reverb {
class Kernel{
 double sr=48000;std::array<Line,2> pre;std::array<Line,8> comb;std::array<Line,4> allpass;std::array<float,8> lp{};Ducker duck;
 std::array<float,8> combSamples{},feedback{};std::array<float,4> apSamples{};float dampingCoeff=0;
 void update(){const float scales[]={.7f,.9f,.85f,.95f,1.15f,1.45f,.48f,1.7f},times[]={23.1f,29.7f,31.9f,37.1f,25.9f,32.3f,34.9f,41.1f};const float character[]={.9f,1.f,.5f,1.25f,.9f,1.1f,.75f,1.15f};dampingCoeff=std::clamp(damp*.85f*character[model],0.f,.97f);for(int k=0;k<8;++k){float seconds=times[k]*.001f*scales[model]*(.6f+size);combSamples[k]=float(sr*seconds);feedback[k]=std::min(float(std::pow(.001,double(seconds)/std::max(.2f,decay))),.995f);}for(int c=0;c<2;++c)for(int j=0;j<2;++j)apSamples[c*2+j]=float(sr*.001*(4.1f+j*3.1f+c*.7f)*scales[model]);}
 float pd=24,decay=1.25f,size=.45f,diff=.72f,damp=.48f,w=.8f,amount=.55f,mix=.1f;int model=0;
public:
 void prepare(double sampleRate){sr=sampleRate;for(auto& l:pre)l.prepare(sr,.21);for(auto& l:comb)l.prepare(sr,.16);for(auto& l:allpass)l.prepare(sr,.03);lp={};duck.prepare(sr);update();}
 float duckReductionDb() const noexcept {return duck.reductionDb();}
 void setModel(int m){int next=std::clamp(m,0,7);if(next!=model){model=next;update();}}
 void configure(const float* p){pd=p[0];decay=p[1];size=p[2]*.01f;diff=p[3]*.01f;damp=p[4]*.01f;w=p[5]*.01f;amount=p[6]*.01f;mix=p[7]*.01f;duck.configure(p[8],p[9],p[10],p[11],p[12]);update();}
 void process(float* x,int n,float detector=-1.f){if(n<1)return;const float l=x[0],r=n==2?x[1]:l;float in[2]{l,r},out[2]{};
 for(int c=0;c<2;++c){float p=pd<.01f?in[c]:pre[c].read(float(sr*.001*pd));pre[c].push(in[c]);float sum=0;
  for(int j=0;j<4;++j){int k=c*4+j;float y=comb[k].read(combSamples[k]);lp[k]=(1-dampingCoeff)*y+dampingCoeff*lp[k];comb[k].push(p+feedback[k]*lp[k]);sum+=y*.25f;}
  for(int j=0;j<2;++j){int k=c*2+j;float d=apSamples[k];float z=allpass[k].read(d),g=.65f*diff;float y=z-g*sum;allpass[k].push(sum+g*y);sum=y;}out[c]=sum;
 }
 width(out[0],out[1],w);float dg=duck.process(detector>=0.f?detector:std::max(std::abs(l),std::abs(r)),amount);
 x[0]=l+mix*dg*(n==1?(out[0]+out[1])*.5f:out[0]);if(n==2)x[1]=r+mix*dg*out[1];}
};
}

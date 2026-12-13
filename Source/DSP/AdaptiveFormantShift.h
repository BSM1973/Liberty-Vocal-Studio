#pragma once
#include "AdaptiveEnvelope.h"
#include "PitchShift.h"
namespace liberty::pitch {
// QA-only adaptive residual/resynthesis. Preserve decimated tap spacing at
// host rate. Time-varying filter and spectral images still need qualification.
class AdaptiveFormantShift {
 AdaptiveEnvelope model;GrainShift shift;std::array<std::array<float,256>,2> input{},output{};int head=0,stride=4;unsigned faults=0;
public:
 void prepare(double sr){model.prepare(sr);stride=model.spacing();shift.prepare(sr);input={};output={};head=0;faults=0;}
 void reset(double sr){model.prepare(sr);stride=model.spacing();shift.reset();input={};output={};head=0;faults=0;}
 void setRatio(float r){shift.setRatio(r);}
 void setFundamental(float hz){shift.setFundamental(hz);}
 unsigned fallbackCount()const{return faults;}
 bool ready()const{return model.ready();}
 void process(float* x,int n){if(n<1||n>2)return;model.push(x[0]);const auto& a=model.coefficients();float original[2]{x[0],n==2?x[1]:x[0]};
 for(int c=0;c<n;++c){double e=x[c];for(int j=1;j<=12;++j)e+=a[j]*input[c][(head-j*stride+256)&255];input[c][head]=x[c];x[c]=float(e);}
 shift.process(x,n);for(int c=0;c<n;++c){double y=x[c];for(int j=1;j<=12;++j)y-=a[j]*output[c][(head-j*stride+256)&255];if(!std::isfinite(y)||std::abs(y)>8.){++faults;output[c]={};y=0;}output[c][head]=float(y);x[c]=float(y);}head=(head+1)&255;}
};
}
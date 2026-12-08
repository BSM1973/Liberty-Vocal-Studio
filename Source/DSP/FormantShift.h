#pragma once
#include "FormantEnvelope.h"
#include "PitchShift.h"
namespace liberty::pitch {
// Fixed-envelope qualification path, intentionally not exposed in production.
// Train on a voiced segment, then whiten, shift residual, and resynthesize.
class FormantShift {
 std::array<Envelope<12>,2> filter;GrainShift shifter;bool ready=false;
public:
 void prepare(double sr){shifter.prepare(sr);filter={};ready=false;}
 bool fit(const float* x,int n){ready=filter[0].fit(x,n)&&filter[1].fit(x,n);for(auto& f:filter)f.reset();return ready;}
 void setRatio(float r){shifter.setRatio(r);}
 void process(float* x,int n){if(ready)for(int c=0;c<n;++c)x[c]=filter[c].residual(x[c]);shifter.process(x,n);if(ready)for(int c=0;c<n;++c)x[c]=filter[c].resynth(x[c]);}
};
}
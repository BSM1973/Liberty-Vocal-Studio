#include "DSP/VocalRegister.h"
using namespace liberty::pitch;
int main(){RegisterTracker r;for(float hz:{100.f,220.f,440.f}){r.reset();for(int i=0;i<100;++i)r.update(hz,.99f);auto expected=hz<145?Register::Low:hz>315?Register::High:Register::Middle;if(r.update(hz,.99f)!=expected)return 1;for(int i=0;i<20;++i)r.update(0,0);if(r.centerHz()!=0)return 2;}return 0;}
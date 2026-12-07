#include <juce_audio_utils/juce_audio_utils.h>
#include "DSP/MacroMap.h"
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
int main(){if(liberty::dsp::mapped(2,.5f,5,-12,12)!=2)return 1;
 std::unique_ptr<AudioProcessor> p(createPluginFilter());
 const char* ids[]={"gate_enabled","eq_enabled","deesser_enabled","compressor_enabled","saturation_enabled"};
 auto enable=[&](bool on){for(auto* par:p->getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par))for(auto id:ids)if(q->getParameterID()==id)q->setValueNotifyingHost(on?1.f:0.f);};
 for(double sr:{44100.,48000.,88200.,96000.,176400.,192000.})for(int n:{32,64,128,256,512}){enable(false);p->prepareToPlay(sr,n);if(p->getLatencySamples()!=0)return 2;AudioBuffer<float> b(2,n);MidiBuffer midi;b.clear();b.setSample(0,0,.25f);b.setSample(1,0,.25f);p->processBlock(b,midi);if(std::abs(b.getSample(0,0)-.25f)>1e-6f)return 3;for(int i=1;i<n;++i)if(std::abs(b.getSample(0,i))>1e-6f)return 4;
 enable(true);p->prepareToPlay(sr,n);b.clear();b.setSample(0,0,.25f);b.setSample(1,0,.25f);p->processBlock(b,midi);if(!std::isfinite(b.getSample(0,0))||std::abs(b.getSample(0,0))<1e-8f)return 5;for(int block=0;block<30;++block){for(int i=0;i<n;++i)for(int c=0;c<2;++c)b.setSample(c,i,.4f*float(std::sin(6.28318530718*2000*(block*n+i)/sr)));p->processBlock(b,midi);for(int i=0;i<n;++i)if(!std::isfinite(b.getSample(0,i))||std::abs(b.getSample(0,i)-b.getSample(1,i))>1e-5f)return 6;}p->releaseResources();}
 return 0;}
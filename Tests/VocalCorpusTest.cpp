#include "Presets/PresetApply.h"
#include <juce_audio_formats/juce_audio_formats.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <memory>
#include <string>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace juce;
using namespace liberty::presets;

static bool set(AudioProcessor& p,const char* id,float raw){
 for(auto* par:p.getParameters())if(auto* q=dynamic_cast<RangedAudioParameter*>(par);q&&q->getParameterID()==id){
  q->setValueNotifyingHost(q->convertTo0to1(raw));return true;
 }return false;
}
static bool writeWav(const File& file,const AudioBuffer<float>& audio,double rate){
 WavAudioFormat wav;
 auto stream=file.createOutputStream();if(!stream||stream->failedToOpen())return false;
 std::unique_ptr<AudioFormatWriter> writer(wav.createWriterFor(stream.get(),rate,unsigned(audio.getNumChannels()),24,StringPairArray{},0));
 if(!writer)return false;
 stream.release();return writer->writeFromAudioSampleBuffer(audio,0,audio.getNumSamples());
}
static bool readClip(const File& file,AudioBuffer<float>& audio,double& rate){
 AudioFormatManager formats;formats.registerBasicFormats();
 std::unique_ptr<AudioFormatReader> reader(formats.createReaderFor(file));
 if(!reader||reader->numChannels<1||reader->numChannels>2||reader->lengthInSamples<1)return false;
 rate=reader->sampleRate;
 const std::array<double,6> rates{44100.,48000.,88200.,96000.,176400.,192000.};
 if(std::find(rates.begin(),rates.end(),rate)==rates.end()||reader->lengthInSamples>rate*60.)return false;
 audio.setSize(int(reader->numChannels),int(reader->lengthInSamples));
 if(!reader->read(&audio,0,audio.getNumSamples(),0,true,true))return false;
 double energy=0;
 for(int ch=0;ch<audio.getNumChannels();++ch)for(int i=0;i<audio.getNumSamples();++i){
  float x=audio.getSample(ch,i);if(!std::isfinite(x))return false;energy+=double(x)*x;
 }
 return energy>1e-10;
}
static bool qualify(const File& file,const File& out,bool all){
 AudioBuffer<float> input;double rate=0;
 if(!readClip(file,input,rate)){std::cerr<<"Unsupported, silent or unreadable clip: "<<file.getFullPathName()<<"\n";return false;}
 const auto bank=makeBank();if(bank.size()!=200)return false;
 const std::array<size_t,5> audition{0,20,65,95,199};
 const int ch=input.getNumChannels(),len=input.getNumSamples(),tail=int(rate),n=128;
 double inputEnergy=0;for(int c=0;c<ch;++c)for(int i=0;i<len;++i){const double x=input.getSample(c,i);inputEnergy+=x*x;}
 bool ok=true;int cases=0;
 for(size_t index=0;index<bank.size();++index){
  if(!all&&std::find(audition.begin(),audition.end(),index)==audition.end())continue;
  std::unique_ptr<AudioProcessor> p(createPluginFilter());
  auto layout=p->getBusesLayout();layout.inputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());layout.outputBuses.set(0,ch==1?AudioChannelSet::mono():AudioChannelSet::stereo());
  if(!p->setBusesLayout(layout)||!set(*p,"pitch_studio",0)||!apply(*p,bank[index])||!set(*p,"pitch_analysis_enabled",1))return false;
  p->prepareToPlay(rate,n);if(p->getLatencySamples()!=0)return false;
  AudioBuffer<float> block(ch,n),rendered(ch,len+tail);MidiBuffer midi;
  double energy=0,tailEnergy=0,peak=0,jump=0;long long clips=0;std::array<float,2> prev{};
  for(int pos=0;pos<len+tail;pos+=n){
   const int valid=std::min(n,len+tail-pos),available=std::max(0,std::min(n,len-pos));
   block.clear();for(int c=0;c<ch;++c)if(available>0)block.copyFrom(c,0,input,c,pos,available);
   p->processBlock(block,midi);if(p->getLatencySamples()!=0)return false;
   for(int c=0;c<ch;++c)for(int i=0;i<valid;++i){
    const float x=block.getSample(c,i);if(!std::isfinite(x)||std::abs(x)>8.f)return false;
    rendered.setSample(c,pos+i,x);peak=std::max(peak,double(std::abs(x)));clips+=std::abs(x)>=1.f;
    jump=std::max(jump,double(std::abs(x-prev[size_t(c)])));prev[size_t(c)]=x;
    if(pos+i<len)energy+=double(x)*x;else tailEnergy+=double(x)*x;
   }
  }
  p->releaseResources();
  if(energy<=1e-10)return false;
  const double inRms=std::sqrt(inputEnergy/(double(len)*ch)),outRms=std::sqrt(energy/(double(len)*ch));
  std::cout<<"render,"<<file.getFileName()<<","<<bank[index].id<<","<<rate<<","<<ch<<","<<inRms<<","<<outRms<<","<<20.*std::log10(outRms/inRms)<<","<<peak<<","<<clips<<","<<jump<<","<<std::sqrt(tailEnergy/(double(tail)*ch))<<"\n";
  if(clips>0){std::cerr<<"Output overload; audition WAV omitted: "<<bank[index].id<<"\n";ok=false;}
  else {
   const auto dest=out.getNonexistentChildFile(file.getFileNameWithoutExtension()+"_"+String(bank[index].id),".wav",false);
   if(!writeWav(dest,rendered,rate))return false;
  }
  ++cases;
 }
 return ok&&cases==(all?200:5);
}
int main(int argc,char** argv){
 std::cout<<"type,source,preset,rate,channels,input_rms,output_rms,gain_db,sample_peak,overload_samples,max_jump,tail_rms\n";
 if(argc==2&&std::string(argv[1])=="--self-test"){
  const auto dir=File::getSpecialLocation(File::tempDirectory).getNonexistentChildFile("LibertyVocalCorpusTest","",false);
  if(dir.createDirectory().failed())return 1;
  const auto file=dir.getChildFile("synthetic_fixture.wav");AudioBuffer<float> fixture(1,12000);
  for(int i=0;i<fixture.getNumSamples();++i)fixture.setSample(0,i,.12f*float(std::sin(6.28318530718*220*i/48000.)));
  const bool ok=writeWav(file,fixture,48000.)&&qualify(file,dir,false)&&dir.findChildFiles(File::findFiles,false,"*.wav").size()==6;
  dir.deleteRecursively();std::cout<<"Synthetic WAV harness self-test only; not real vocal qualification.\n";return ok?0:2;
 }
 if((argc!=4&&argc!=5)||std::string(argv[1])!="--corpus"||(argc==5&&std::string(argv[4])!="--all")){std::cerr<<"Usage: VocalCorpusTest --corpus INPUT_DIRECTORY OUTPUT_DIRECTORY [--all]\n";return 3;}
 const auto input=File::getCurrentWorkingDirectory().getChildFile(String::fromUTF8(argv[2]));
 const auto out=File::getCurrentWorkingDirectory().getChildFile(String::fromUTF8(argv[3]));
 if(!input.isDirectory()||input==out||out.createDirectory().failed())return 4;
 const auto files=input.findChildFiles(File::findFiles,false,"*.wav;*.WAV;*.aif;*.aiff;*.AIF;*.AIFF");
 if(files.isEmpty())return 5;
 bool ok=true;for(const auto& file:files)if(!qualify(file,out,argc==5))ok=false;
 return ok?0:6;
}

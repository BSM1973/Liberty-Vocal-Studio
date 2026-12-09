#include "Presets/UserBankFile.h"
#include <memory>
#include <cmath>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
int main(){std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());UserBank bank;
 if(!bank.save(*p,"Studio Vocal")||!bank.save(*p,juce::String::fromUTF8("Voix \xc3\xa9toil\xc3\xa9""e")))return 1;
 auto folder=juce::File::getSpecialLocation(juce::File::tempDirectory).getNonexistentChildFile("LibertyVocalPresetQA","",false);if(folder.createDirectory().failed())return 2;
 struct Cleanup{juce::File path;~Cleanup(){path.deleteRecursively();}} cleanup{folder};
 auto path=folder.getChildFile("VocalBank.lvbank");if(UserBankFile::exportBank(bank,path).failed()||!path.existsAsFile())return 3;
 UserBank imported;if(UserBankFile::importBank(imported,*p,path).failed()||imported.all().size()!=2)return 4;
 for(size_t i=0;i<2;++i){auto& a=bank.all()[i];auto& b=imported.all()[i];if(a.id!=b.id||a.name!=b.name||a.values.size()!=b.values.size())return 5;for(size_t j=0;j<a.values.size();++j)if(a.values[j].first!=b.values[j].first||std::abs(a.values[j].second-b.values[j].second)>1e-6f)return 6;}
 auto bad=folder.getChildFile("broken.lvbank");if(!bad.replaceWithText("<LibertyUserPresets schema=\"99\"/>")||UserBankFile::importBank(imported,*p,bad).wasOk()||imported.all().size()!=2)return 7;
 if(!bad.replaceWithText("<!DOCTYPE x [<!ENTITY z SYSTEM \"file:///invalid\">]><LibertyUserPresets schema=\"1\"/>")||UserBankFile::importBank(imported,*p,bad).wasOk())return 8;
 if(UserBankFile::importBank(imported,*p,folder.getChildFile("missing")).wasOk())return 9;
 if(!imported.recall(*p,0))return 10;return 0;}
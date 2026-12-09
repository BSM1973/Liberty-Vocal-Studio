#include "Presets/ProjectUserBank.h"
#include <memory>
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
using namespace liberty::presets;
int main(){std::unique_ptr<juce::AudioProcessor> p(createPluginFilter());ProjectUserBank bank;
 if(!bank.save(*p,"Source chain"))return 1;
 auto folder=juce::File::getSpecialLocation(juce::File::tempDirectory).getNonexistentChildFile("LibertyProjectBankQA","",false);if(folder.createDirectory().failed())return 2;
 struct Cleanup{juce::File path;~Cleanup(){path.deleteRecursively();}} cleanup{folder};
 auto path=folder.getChildFile("Source.lvbank");if(bank.exportFile(path).failed())return 3;
 ProjectUserBank target;if(!target.save(*p,"Old chain")||!target.recall(*p,target.items()[0].first))return 4;
 auto bad=folder.getChildFile("bad.lvbank");if(!bad.replaceWithText("<broken/>")||target.importFile(*p,bad).wasOk()||target.activeName()!="Old chain")return 5;
 if(target.importFile(*p,path).failed()||target.items()!=bank.items()||target.activeName().isNotEmpty())return 6;
 auto root=target.snapshot();ProjectUserBank restored;if(!restored.restore(root,*p)||restored.items()!=bank.items()||!restored.recall(*p,restored.items()[0].first))return 7;return 0;}
#pragma once
#include "UserBank.h"
namespace liberty::presets {
// Explicit caller-selected file only, outside audio thread. No implicit global writes.
class UserBankFile {
 static constexpr int64_t maxBytes=8*1024*1024;
public:
 static juce::Result exportBank(const UserBank& bank,const juce::File& destination){
  auto xml=bank.serialize().createXml();if(!xml)return juce::Result::fail("Unable to serialize user presets");
  auto data=xml->toString();if(int64_t(data.getNumBytesAsUTF8())>maxBytes)return juce::Result::fail("Preset bank exceeds file limit");
  if(!destination.getParentDirectory().isDirectory())return juce::Result::fail("Destination folder not available");
  juce::TemporaryFile temp(destination);
  if(!temp.getFile().replaceWithText(data,false,false,"\n")||!temp.overwriteTargetFileWithTemporary())return juce::Result::fail("Unable to write preset bank");
  return juce::Result::ok();
 }
 static juce::Result importBank(UserBank& bank,juce::AudioProcessor& p,const juce::File& source){
  if(!source.existsAsFile()||source.getSize()<=0||source.getSize()>maxBytes)return juce::Result::fail("Invalid preset bank file size");
  juce::FileInputStream stream(source);if(!stream.openedOk())return juce::Result::fail("Unable to open preset bank");
  juce::MemoryBlock bytes;stream.readIntoMemoryBlock(bytes,maxBytes+1);if(bytes.getSize()==0||bytes.getSize()>size_t(maxBytes))return juce::Result::fail("Invalid preset bank file size");
  auto data=juce::String::fromUTF8(static_cast<const char*>(bytes.getData()),int(bytes.getSize()));if(data.containsIgnoreCase("<!DOCTYPE")||data.containsIgnoreCase("<!ENTITY"))return juce::Result::fail("External entities are not permitted");
  auto xml=juce::XmlDocument::parse(data);if(!xml||!bank.restore(juce::ValueTree::fromXml(*xml),p))return juce::Result::fail("Unsupported or invalid preset bank");
  return juce::Result::ok();
 }
};
}
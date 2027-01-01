#include "Plugin.h"
#include "Editor.h"
VoiceProcessor::VoiceProcessor(): AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),state(*this,nullptr,"VoiceStudio",voice::layout()){
 for(int i=0;i<voice::count;++i)values[i]=state.getRawParameterValue(voice::params[i].id);
 for(int i=0;i<9;++i)names[i]=voice::tr(voice::presetNames[i]);
}
void VoiceProcessor::prepareToPlay(double sr,int maxBlock){dsp.prepare(float(sr),maxBlock);setLatencySamples(dsp.delaySamples());monitorArmed.store(false);monitorRamp=0;rampLength=juce::jmax(1,int(sr*.025));}
bool VoiceProcessor::isBusesLayoutSupported(const BusesLayout& l)const{
 auto i=l.getMainInputChannelSet(),o=l.getMainOutputChannelSet();return i==o&&(o==juce::AudioChannelSet::mono()||o==juce::AudioChannelSet::stereo());
}
std::array<float,voice::count> VoiceProcessor::snapshot()const{
 std::array<float,voice::count> a{};for(int i=0;i<voice::count;++i)a[i]=values[i]?values[i]->load(std::memory_order_relaxed):voice::params[i].initial;return a;
}
void VoiceProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer& m){m.clear();dsp.process(b,snapshot());monitorSafety(b);}
void VoiceProcessor::processBlockBypassed(juce::AudioBuffer<float>& b,juce::MidiBuffer& m){m.clear();auto a=snapshot();a[voice::idIndex("bypass")]=1;dsp.process(b,a);monitorSafety(b);}
juce::AudioProcessorEditor* VoiceProcessor::createEditor(){return new VoiceEditor(*this);}
void VoiceProcessor::applySlot(juce::ValueTree slot){for(auto& p:voice::params)if(p.group>=0 && slot.hasProperty(p.id)){float x=float(slot.getProperty(p.id));if(std::isfinite(x))voice::setValue(state,p.id,juce::jlimit(p.min,p.max,x));}}
void VoiceProcessor::setCurrentProgram(int i){
 i=juce::jlimit(0,8,i);juce::ValueTree copy;
 {juce::ScopedLock l(slotLock);copy=slots[i].createCopy();}
 if(copy.isValid())applySlot(copy);else voice::factory(state,i);
 selected.store(i);updateHostDisplay(juce::AudioProcessor::ChangeDetails().withProgramChanged(true));
}
const juce::String VoiceProcessor::getProgramName(int i){juce::ScopedLock l(slotLock);return names[juce::jlimit(0,8,i)];}
void VoiceProcessor::changeProgramName(int i,const juce::String& nm){juce::ScopedLock l(slotLock);auto cleanName=nm.trim().substring(0,18);if(cleanName.isNotEmpty())names[juce::jlimit(0,8,i)]=cleanName;}
void VoiceProcessor::saveCurrentSlot(const juce::String& name){
 const int i=selected.load();auto a=snapshot();juce::ValueTree v("Slot");
 for(int n=0;n<voice::count;++n)if(voice::params[n].group>=0)v.setProperty(voice::params[n].id,a[n],nullptr);
 {juce::ScopedLock l(slotLock);slots[i]=v;auto nm=name.trim().substring(0,18);if(nm.isNotEmpty())names[i]=nm;}
 updateHostDisplay(juce::AudioProcessor::ChangeDetails().withProgramChanged(true).withNonParameterStateChanged(true));
}
void VoiceProcessor::resetCurrentSlot(){
 const int i=selected.load();{juce::ScopedLock l(slotLock);slots[i]={};names[i]=voice::tr(voice::presetNames[i]);}voice::factory(state,i);updateHostDisplay(juce::AudioProcessor::ChangeDetails().withProgramChanged(true).withNonParameterStateChanged(true));
}
void VoiceProcessor::getStateInformation(juce::MemoryBlock& dest){
 auto copy=state.copyState();copy.setProperty("activeSlot",selected.load(),nullptr);juce::ValueTree saved("UserSlots");
 {juce::ScopedLock l(slotLock);for(int i=0;i<9;++i){juce::ValueTree n("Entry");n.setProperty("index",i,nullptr);n.setProperty("name",names[i],nullptr);if(slots[i].isValid())n.addChild(slots[i].createCopy(),-1,nullptr);saved.addChild(n,-1,nullptr);}}
 if(auto old=copy.getChildWithName("UserSlots");old.isValid())copy.removeChild(old,nullptr);copy.appendChild(saved,nullptr);if(auto xml=copy.createXml())copyXmlToBinary(*xml,dest);
}
void VoiceProcessor::setStateInformation(const void* data,int size){
 if(auto xml=getXmlFromBinary(data,size)){auto v=juce::ValueTree::fromXml(*xml);if(!v.hasType("VoiceStudio"))return;
  auto saved=v.getChildWithName("UserSlots");
  {juce::ScopedLock l(slotLock);for(int i=0;i<9;++i){slots[i]={};names[i]=voice::tr(voice::presetNames[i]);}if(saved.isValid()){for(auto n:saved){int i=int(n.getProperty("index",-1));if(i<0||i>=9)continue;auto nm=n.getProperty("name").toString().trim().substring(0,18);if(nm.isNotEmpty())names[i]=nm;slots[i]=n.getChildWithName("Slot").createCopy();}}}
  selected.store(juce::jlimit(0,8,int(v.getProperty("activeSlot",0))));if(saved.isValid())v.removeChild(saved,nullptr);state.replaceState(v);
 }
}
void VoiceProcessor::monitorSafety(juce::AudioBuffer<float>& b){
 if(!isStandalone())return;
 if(!monitorArmed.load()){b.clear();monitorRamp=0;dsp.outLevel.store(0);return;}
 float peak=0;
 for(int n=0;n<b.getNumSamples();++n){monitorRamp=std::min(1.f,monitorRamp+1.f/rampLength);for(int c=0;c<b.getNumChannels();++c){const float y=juce::jlimit(-1.f,1.f,voice::clean(b.getSample(c,n))*monitorRamp);b.setSample(c,n,y);peak=std::max(peak,std::abs(y));}}
 dsp.outLevel.store(peak);
}
bool VoiceProcessor::exportBank(const juce::File& f){juce::MemoryBlock b;getStateInformation(b);return b.getSize()>0&&f.replaceWithData(b.getData(),b.getSize());}
bool VoiceProcessor::importBank(const juce::File& f){
 if(!f.existsAsFile()||f.getSize()<=0||f.getSize()>1024*1024)return false;
 juce::MemoryBlock b;if(!f.loadFileAsData(b))return false;
 auto xml=getXmlFromBinary(b.getData(),int(b.getSize())); if(!xml||!xml->hasTagName("VoiceStudio"))return false;
 auto tree=juce::ValueTree::fromXml(*xml);if(!tree.hasType("VoiceStudio"))return false;
 for(auto& d:voice::params){auto node=tree.getChildWithProperty("id",d.id);if(!node.isValid()||!node.hasProperty("value"))return false;float value=float(node.getProperty("value"));if(!std::isfinite(value)||value<d.min||value>d.max)return false;}
 setStateInformation(b.getData(),int(b.getSize()));return true;
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new VoiceProcessor();}

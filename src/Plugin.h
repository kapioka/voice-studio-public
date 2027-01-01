#pragma once
#include "Dsp.h"
#include <juce_audio_utils/juce_audio_utils.h>
class VoiceProcessor final: public juce::AudioProcessor {
public:
 VoiceProcessor();
 void prepareToPlay(double,int) override;
 void releaseResources() override {}
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 void processBlockBypassed(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override;
 bool hasEditor() const override{return true;}
 const juce::String getName() const override{return "Voice Studio";}
 bool acceptsMidi() const override{return false;}
 bool producesMidi() const override{return false;}
 bool isMidiEffect() const override{return false;}
 double getTailLengthSeconds() const override{return 8.0;}
 int getNumPrograms() override{return 9;}
 int getCurrentProgram() override{return selected.load();}
 void setCurrentProgram(int) override;
 const juce::String getProgramName(int) override;
 void changeProgramName(int,const juce::String&) override;
 void getStateInformation(juce::MemoryBlock&) override;
 void setStateInformation(const void*,int) override;
 void saveCurrentSlot(const juce::String&);
 void resetCurrentSlot();
 bool isStandalone() const { return wrapperType==wrapperType_Standalone; }
 void setMonitor(bool on){ if(isStandalone())monitorArmed.store(on); }
 bool monitorEnabled()const{return !isStandalone()||monitorArmed.load();}
 bool exportBank(const juce::File&);
 bool importBank(const juce::File&);
 juce::AudioProcessorValueTreeState state;
 voice::Dsp dsp;
 std::atomic<int> selected{0};
private:
 std::atomic<bool> monitorArmed{false};
 float monitorRamp=0.0f;
 int rampLength=480;
 void monitorSafety(juce::AudioBuffer<float>&);
 std::array<std::atomic<float>*,voice::count> values{};
 juce::CriticalSection slotLock;
 std::array<juce::ValueTree,9> slots;
 std::array<juce::String,9> names;
 std::array<float,voice::count> snapshot() const;
 void applySlot(juce::ValueTree);
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VoiceProcessor)
};

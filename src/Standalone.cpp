#include "Plugin.h"
#include "Editor.h"
#include <juce_gui_extra/juce_gui_extra.h>
class VoiceApplication final: public juce::JUCEApplication {
public:
 const juce::String getApplicationName() override{return "Voice Studio";}
 const juce::String getApplicationVersion() override{return "0.1.0";}
 bool moreThanOneInstanceAllowed() override{return false;}
 void anotherInstanceStarted(const juce::String&) override{}
 void initialise(const juce::String&) override{
  SoftLook::installDeviceTranslations();
  juce::PropertiesFile::Options o;o.applicationName="Voice Studio";o.filenameSuffix="settings";o.folderName="Kapioka/VoiceStudio";o.osxLibrarySubFolder="Application Support";properties.setStorageParameters(o);
  juce::AudioProcessor::setTypeOfNextNewPlugin(juce::AudioProcessor::wrapperType_Standalone);
  processor=std::make_unique<VoiceProcessor>();
  juce::AudioProcessor::setTypeOfNextNewPlugin(juce::AudioProcessor::wrapperType_Undefined);
  if(auto* settings=properties.getUserSettings()){
   juce::MemoryBlock b;if(b.fromBase64Encoding(settings->getValue("voiceState"))&&b.getSize()<=1024*1024)processor->setStateInformation(b.getData(),int(b.getSize()));
  }
  processor->setMonitor(false);
  auto editor=std::unique_ptr<VoiceEditor>(dynamic_cast<VoiceEditor*>(processor->createEditor()));
  editor->openAudioSettings=[this]{showAudioSettings();};
  window=std::make_unique<Window>("Voice Studio",SoftLook::bg, *this);
  window->setUsingNativeTitleBar(true);window->setResizable(true,true);window->setContentOwned(editor.release(),true);window->setResizeLimits(800,600,1440,1080);
  window->centreWithSize(window->getWidth(),window->getHeight());window->setVisible(true);
  std::unique_ptr<juce::XmlElement> xml;if(auto* st=properties.getUserSettings())xml=juce::parseXML(st->getValue("audioDevice"));
  juce::String error=devices.initialise(2,2,xml.get(),true);
  player.setProcessor(processor.get());devices.addAudioCallback(&player);
  if(error.isNotEmpty())showAudioSettings();
 }
 void shutdown() override{
  if(processor)processor->setMonitor(false);
  devices.removeAudioCallback(&player);player.setProcessor(nullptr);
  if(auto* st=properties.getUserSettings()){
    if(auto xml=devices.createStateXml())st->setValue("audioDevice",xml->toString());
    if(processor){juce::MemoryBlock b;processor->getStateInformation(b);st->setValue("voiceState",b.toBase64Encoding());}
    st->saveIfNeeded();
  }
  if(settingsDialog)settingsDialog->exitModalState(0);
  window.reset();processor.reset();devices.closeAudioDevice();properties.closeFiles();
 }
 void systemRequestedQuit() override{quit();}
private:
 struct Window final:juce::DocumentWindow{
  VoiceApplication& owner;
  Window(const juce::String& n,juce::Colour col,VoiceApplication& app):DocumentWindow(n,col,allButtons),owner(app){}
  void closeButtonPressed() override{owner.systemRequestedQuit();}
 };
 void showAudioSettings(){
  if(settingsDialog){settingsDialog->toFront(true);return;}
  processor->setMonitor(false);
  auto* c=new DeviceSettingsPanel(devices);
  c->setLookAndFeel(&look);c->onClose=[this]{if(settingsDialog)settingsDialog->exitModalState(0);};
  juce::DialogWindow::LaunchOptions opts;opts.dialogTitle=voice::tr("音声機器の設定");opts.dialogBackgroundColour=SoftLook::bg;opts.content.setOwned(c);opts.escapeKeyTriggersCloseButton=true;opts.useNativeTitleBar=false;opts.resizable=true;opts.componentToCentreAround=window.get();
  settingsDialog=opts.launchAsync();if(settingsDialog){settingsDialog->setLookAndFeel(&look);settingsDialog->setTitleBarHeight(0);settingsDialog->setResizeLimits(590,490,1000,800);}
 }
 juce::ApplicationProperties properties;
 juce::AudioDeviceManager devices;
 juce::AudioProcessorPlayer player;
 SoftLook look;
 std::unique_ptr<VoiceProcessor> processor;
 std::unique_ptr<Window> window;
 juce::Component::SafePointer<juce::DialogWindow> settingsDialog;
};
START_JUCE_APPLICATION(VoiceApplication)

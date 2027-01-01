#pragma once
#include "Plugin.h"
class SoftLook final: public juce::LookAndFeel_V4 {
public:
 SoftLook();
 juce::Font getTextButtonFont(juce::TextButton&,int) override;
 juce::Font getLabelFont(juce::Label&) override;
 juce::Label* createSliderTextBox(juce::Slider&) override;
 void drawLabel(juce::Graphics&,juce::Label&) override;
 void drawButtonBackground(juce::Graphics&,juce::Button&,const juce::Colour&,bool,bool) override;
 void drawButtonText(juce::Graphics&,juce::TextButton&,bool,bool) override;
 void drawRotarySlider(juce::Graphics&,int,int,int,int,float,float,float,juce::Slider&) override;
 void drawToggleButton(juce::Graphics&,juce::ToggleButton&,bool,bool) override;
 void drawComboBox(juce::Graphics&,int,int,bool,int,int,int,int,juce::ComboBox&) override;
 juce::Font getComboBoxFont(juce::ComboBox&) override;
 void drawTickBox(juce::Graphics&,juce::Component&,float,float,float,float,bool,bool,bool,bool) override;
 void fillTextEditorBackground(juce::Graphics&,int,int,juce::TextEditor&) override;
 void drawTextEditorOutline(juce::Graphics&,int,int,juce::TextEditor&) override;
 static void installDeviceTranslations();
 static juce::Font font(float size,bool bold=false);
 static const juce::Colour bg,ink,muted,accent,shadow,highlight;
};
class DeviceSettingsPanel final:public juce::Component {
public:
 explicit DeviceSettingsPanel(juce::AudioDeviceManager&);
 void paint(juce::Graphics&) override;
 void resized() override;
 std::function<void()> onClose;
 void mouseDown(const juce::MouseEvent&) override;
 void mouseDrag(const juce::MouseEvent&) override;
private:
 juce::ComponentDragger dragger;
 juce::AudioDeviceSelectorComponent selector;
 juce::TextButton close;
};
class VoiceEditor final: public juce::AudioProcessorEditor,private juce::Timer {
 struct Control {
   juce::Label label;juce::Slider slider;std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attach;
   Control(juce::Component&,VoiceProcessor&,const char*,const char*,bool macro);
   void setBounds(juce::Rectangle<int>);
 };
 struct Group:juce::Component {
   int group;juce::ToggleButton toggle;std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attach;
   std::vector<std::unique_ptr<Control>> controls;
   Group(VoiceProcessor&,int);
   void paint(juce::Graphics&) override;
   void resized() override;
   int heightFor(int width)const;
   void refreshLighting();
 };
public:
 explicit VoiceEditor(VoiceProcessor&);
 ~VoiceEditor() override;
 void paint(juce::Graphics&) override;
 void resized() override;
 void setDetail(bool);
 void refreshSlots();
 std::function<void()> openAudioSettings;
private:
 void timerCallback() override;
 void layoutGroups();
 void chooseBank(bool saving);
 void meter(juce::Graphics&,juce::Rectangle<int>,float,const juce::String&);
 VoiceProcessor& processor;SoftLook look;
 std::array<juce::TextButton,9> presetButtons;
 std::array<juce::Label,3> categoryLabels;
 std::vector<std::unique_ptr<Control>> macros;
 std::vector<std::unique_ptr<Group>> groups;
 juce::TextButton bypass{voice::tr("原音比較")},detail{voice::tr("詳細調整")},save{voice::tr("選択枠に保存")},reset{voice::tr("初期音色に戻す")},mainTab{voice::tr("音声処理")},spaceTab{voice::tr("歌・演出 / 空間系")};
 std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttach;
 juce::TextButton monitor{voice::tr("試聴 OFF")},exportBtn{voice::tr("設定を書出")},importBtn{voice::tr("設定を読込")},audioBtn{voice::tr("音声機器")};
 juce::TextEditor slotName;
 juce::Label status;
 std::unique_ptr<juce::FileChooser> chooser;
 juce::Viewport scroll;
 juce::Component detailBody;
 bool expanded=false,space=false;
 float in=0,out=0,gr=0;
 juce::Rectangle<int> meterIn,meterOut;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VoiceEditor)
};

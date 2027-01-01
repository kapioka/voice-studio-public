#include "Editor.h"
using namespace juce;
const Colour SoftLook::bg=Colour(0xfff3eee7),SoftLook::ink=Colour(0xff28241f),SoftLook::muted=Colour(0xff675e52),SoftLook::accent=Colour(0xffffbd36),SoftLook::shadow=Colour(0xffb9ab97),SoftLook::highlight=Colour(0xfffffdf8);
Font SoftLook::font(float s,bool bold){return Font("Yu Gothic UI",s,bold?Font::bold:Font::plain);}
SoftLook::SoftLook(){
 setColourScheme(LookAndFeel_V4::getLightColourScheme());
 // Every editable/list surface follows the same warm light palette.
 const auto field=Colour(0xfff4efe7), border=Colour(0xffc2b5a4), select=Colour(0xffffdc85);
 setColour(ComboBox::backgroundColourId,field);setColour(ComboBox::textColourId,ink);setColour(ComboBox::outlineColourId,border);setColour(ComboBox::arrowColourId,muted);setColour(ComboBox::buttonColourId,field);setColour(ComboBox::focusedOutlineColourId,Colour(0xffae781d));
 setColour(PopupMenu::backgroundColourId,field);setColour(PopupMenu::textColourId,ink);setColour(PopupMenu::highlightedBackgroundColourId,select);setColour(PopupMenu::highlightedTextColourId,ink);setColour(PopupMenu::headerTextColourId,muted);
 setColour(ListBox::backgroundColourId,field);setColour(ListBox::textColourId,ink);setColour(ListBox::outlineColourId,border);
 setColour(ToggleButton::textColourId,ink);setColour(ToggleButton::tickColourId,Colour(0xff866224));setColour(ToggleButton::tickDisabledColourId,muted);
 setColour(TextEditor::highlightColourId,select);setColour(TextEditor::highlightedTextColourId,ink);setColour(TextEditor::shadowColourId,Colour(0xffd5cfc4));
 setColour(ResizableWindow::backgroundColourId,bg);setColour(AlertWindow::backgroundColourId,bg);setColour(AlertWindow::textColourId,ink);setColour(AlertWindow::outlineColourId,border);
 setColour(Slider::trackColourId,accent);setColour(Slider::thumbColourId,accent);setColour(Slider::backgroundColourId,Colour(0xffd9d4ca));
 setColour(Label::textColourId,ink);setColour(TextButton::textColourOffId,ink);setColour(TextButton::textColourOnId,ink);
 setColour(Slider::textBoxTextColourId,ink);setColour(Slider::textBoxBackgroundColourId,bg);setColour(Slider::textBoxOutlineColourId,Colour(0xffdedbd4));
 setColour(TextEditor::textColourId,ink);setColour(TextEditor::backgroundColourId,Colour(0xffeae3d9));setColour(TextEditor::outlineColourId,Colour(0xffc2b5a4));setColour(TextEditor::focusedOutlineColourId,Colour(0xffbd8424));
 setColour(ScrollBar::thumbColourId,Colour(0xffc6bca9));
}
Font SoftLook::getTextButtonFont(TextButton& b,int height){return font(b.getButtonText()==String::fromUTF8("×")?23.f:jlimit(13.f,19.f,height*.43f),true);}
Font SoftLook::getLabelFont(Label& l){auto f=l.getFont();f.setTypefaceName("Yu Gothic UI");if(l.findParentComponentOfClass<DeviceSettingsPanel>()!=nullptr){f.setHeight(18.f);f.setBold(true);}return f;}
Label* SoftLook::createSliderTextBox(Slider& s){
 auto* l=LookAndFeel_V4::createSliderTextBox(s);
 l->getProperties().set("voiceValue",true);l->setFont(font(15,true));l->setColour(Label::textColourId,ink);l->setColour(Label::backgroundColourId,Colours::transparentBlack);l->setColour(Label::outlineColourId,Colours::transparentBlack);l->setColour(TextEditor::textColourId,ink);l->setColour(TextEditor::backgroundColourId,bg);return l;
}
namespace {
 // All surfaces are lit from the upper-left; diffuse contact shadows fall down-right.
 const Colour ivory(0xfff8f3eb),warmShade(0xffe0d7ca),darkEdge(0xffb4a692),gold(0xffffbe29);
 void outerGlow(Graphics& g,Rectangle<float> r,float radius,float spread=8.f){
   Path shape;shape.addRoundedRectangle(r,radius);
   DropShadow(Colour(0x80ffb82e),int(spread),{0,1}).drawForPath(g,shape);
   g.setColour(Colour(0x18ffd477));g.fillRoundedRectangle(r.expanded(1.4f),radius+1.4f);
 }
 void softShadow(Graphics& g,const Path& p,float scale=1.f){
   DropShadow(Colour(0x59746855),jmax(2,int(9*scale)),{int(2*scale),int(5*scale)}).drawForPath(g,p);
   DropShadow(Colour(0x4f746855),jmax(1,int(2*scale)),{0,jmax(1,int(2*scale))}).drawForPath(g,p);
 }
 void ceramicFace(Graphics& g,Rectangle<float> r,float radius,bool lit=false,bool pressed=false,bool hovered=false){
   Path p;p.addRoundedRectangle(r,radius);
   if(lit)outerGlow(g,r,radius,9);
   if(!pressed)softShadow(g,p,1.f);
   const auto top=lit?Colour(0xffffe195):(pressed?Colour(0xffe1d8ca):Colour(0xfffffcf7));
   const auto bottom=lit?Colour(0xffffb82a):(pressed?Colour(0xffeee8df):Colour(0xffeee5d9));
   ColourGradient grad(top,r.getX(),r.getY(),bottom,r.getX()+r.getWidth()*.28f,r.getBottom(),false);
   grad.addColour(.28,lit?Colour(0xffffd66b):Colour(0xfff6f1e9));
   g.setGradientFill(grad);g.fillPath(p);
   ColourGradient edge(lit?Colour(0xfffff6cd):Colour(0xfffffdfb),r.getX(),r.getY(),lit?Colour(0xffd99212):darkEdge.withAlpha(.80f),r.getX(),r.getBottom(),false);
   g.setGradientFill(edge);g.strokePath(p,PathStrokeType(lit?1.35f:1.05f));
   g.setColour(Colour(0xfffffdf8).withAlpha(lit?.60f:.86f));g.drawRoundedRectangle(r.reduced(1.2f),jmax(2.f,radius-1),.75f);
   if(hovered){g.setColour(Colours::white.withAlpha(.10f));g.fillPath(p);}
 }
 void recessed(Graphics& g,Rectangle<float> r,float radius){
   if(r.isEmpty())return;
   ColourGradient gradient(Colour(0xffe0d7c9),r.getX(),r.getY(),Colour(0xfff9f4ec),r.getRight(),r.getBottom(),false);
   gradient.addColour(.23,Colour(0xffede6dc));g.setGradientFill(gradient);g.fillRoundedRectangle(r,radius);
   ColourGradient edge(Colour(0xffbbaa95),r.getX(),r.getY(),Colour(0xfffffdf8),r.getX(),r.getBottom(),false);
   g.setGradientFill(edge);g.drawRoundedRectangle(r,radius,1.2f);
   g.setColour(Colours::white.withAlpha(.52f));g.drawRoundedRectangle(r.reduced(1.4f),jmax(1.f,radius-1),.65f);
 }
 void bevelDivider(Graphics& g,int y,float left,float right){
   g.setColour(Colour(0xffc8bba9));g.drawHorizontalLine(y,left,right);
   g.setColour(Colour(0xfffffcf8));g.drawHorizontalLine(y+1,left,right);
 }
 void texture(Graphics& g,Rectangle<int> bounds){
   // Cached, very low-contrast fine-grain. No image from the mockup is baked into controls.
   static const Image tile=[](){Image im(Image::RGB,128,128,true);Image::BitmapData data(im,Image::BitmapData::writeOnly);Random rng(87921);
     for(int y=0;y<128;++y)for(int x=0;x<128;++x){int v=rng.nextInt(3)-1;v+=((x+y)%5==0?1:0);data.setPixelColour(x,y,Colour(uint8(243+v),uint8(238+v),uint8(230+v)));}return im;}();
   g.setTiledImageFill(tile,0,0,1.f);g.fillRect(bounds);
 }
 void warmArc(Graphics& g,const Path& p,float t){
   for(int i=5;i>=1;--i){g.setColour(Colour(0xffffb82c).withAlpha(.038f+.018f*(5-i)));g.strokePath(p,PathStrokeType(t+float(i)*2.4f,PathStrokeType::curved,PathStrokeType::rounded));}
   g.setColour(Colour(0xffd68b00));g.strokePath(p,PathStrokeType(t+1.1f,PathStrokeType::curved,PathStrokeType::rounded));
   g.setColour(gold);g.strokePath(p,PathStrokeType(t,PathStrokeType::curved,PathStrokeType::rounded));
   g.setColour(Colour(0xffffe7a3));g.strokePath(p,PathStrokeType(jmax(1.f,t*.24f),PathStrokeType::curved,PathStrokeType::rounded));
 }
}
void SoftLook::drawLabel(Graphics& g,Label& l){
 if((!bool(l.getProperties().getWithDefault("voiceValue",false))&&dynamic_cast<Slider*>(l.getParentComponent())==nullptr)||l.isBeingEdited()){LookAndFeel_V4::drawLabel(g,l);return;}
 auto b=l.getLocalBounds().toFloat().reduced(1.5f);recessed(g,b,4);g.setColour(ink);g.setFont(font(15,true));g.drawFittedText(l.getText(),l.getLocalBounds().reduced(4,0),Justification::centred,1);
}
void SoftLook::drawButtonBackground(Graphics& g,Button& button,const Colour&,bool over,bool down){
 auto b=button.getLocalBounds().toFloat().reduced(5.f,5.f);b.removeFromBottom(2.f);float radius=std::min(18.f,b.getHeight()*.46f);
 ceramicFace(g,b,radius,button.getToggleState(),down,over);
 if(button.hasKeyboardFocus(true)){g.setColour(Colour(0xff966414));g.drawRoundedRectangle(b.expanded(2),radius+1,1.5f);}
}
void SoftLook::drawButtonText(Graphics& g,TextButton& b,bool,bool){
 g.setColour(b.isEnabled()?ink:muted);g.setFont(getTextButtonFont(b,b.getHeight()));
 g.drawFittedText(b.getButtonText(),b.getLocalBounds().reduced(9,5).translated(0,-1),Justification::centred,2);
}
void SoftLook::drawRotarySlider(Graphics& g,int x,int y,int w,int h,float p,float start,float end,Slider& s){
 auto r=Rectangle<float>(float(x),float(y),float(w),float(h)).reduced(6);float d=std::min(r.getWidth(),r.getHeight());if(d<10)return;
 auto circle=Rectangle<float>(d,d).withCentre(r.getCentre());auto cen=circle.getCentre();
 bool lit=bool(s.getProperties().getWithDefault("voiceLit",true));
 // The well is recessed: its upper edge is dark, lower wall catches light.
 ColourGradient well(Colour(0xffbbad98),circle.getX(),circle.getY(),Colour(0xfffcf8f0),circle.getRight(),circle.getBottom(),false);
 well.addColour(.34,Colour(0xffd1c5b4));well.addColour(.76,Colour(0xffe9dfd1));
 g.setGradientFill(well);g.fillEllipse(circle);g.setColour(Colour(0xfffffbf5).withAlpha(.86f));g.drawEllipse(circle.reduced(.65f),1.f);
 auto inner=circle.reduced(d*.065f);ColourGradient basin(Colour(0xffaaa08e),inner.getX(),inner.getY(),Colour(0xffe4dacb),inner.getRight(),inner.getBottom(),false);g.setGradientFill(basin);g.fillEllipse(inner);
 float radius=d*.406f, stroke=jmax(2.8f,d*.055f);
 Path track;track.addCentredArc(cen.x,cen.y,radius,radius,0,start,end,true);g.setColour(Colour(0xffb9ad9b));g.strokePath(track,PathStrokeType(stroke+1.f,PathStrokeType::curved,PathStrokeType::rounded));
 if(p>0.001f){Path active;active.addCentredArc(cen.x,cen.y,radius,radius,0,start,start+p*(end-start),true);if(lit)warmArc(g,active,stroke);else {g.setColour(Colour(0xffc2b9aa));g.strokePath(active,PathStrokeType(stroke,PathStrokeType::curved,PathStrokeType::rounded));}}
 auto cap=circle.reduced(d*.145f);Path capPath;capPath.addEllipse(cap);softShadow(g,capPath,d/84.f);
 ColourGradient edge(Colour(0xfffffdfa),cap.getX(),cap.getY(),Colour(0xffad9b80),cap.getX(),cap.getBottom(),false);edge.addColour(.45,Colour(0xffe9dfcc));g.setGradientFill(edge);g.fillEllipse(cap);
 auto face=cap.reduced(jmax(1.3f,d*.027f));ColourGradient capG(Colour(0xfffffefa),face.getX()+face.getWidth()*.24f,face.getY()+face.getHeight()*.18f,Colour(0xffcfc0ab),face.getRight(),face.getBottom(),true);capG.addColour(.49,Colour(0xfff8f1e6));capG.addColour(.82,Colour(0xffe6daca));g.setGradientFill(capG);g.fillEllipse(face);
 ColourGradient rim(Colour(0xfffffdf9),cap.getX(),cap.getY(),Colour(0xffb3a38d),cap.getX(),cap.getBottom(),false);g.setGradientFill(rim);g.drawEllipse(cap.reduced(.7f),1.15f);
 g.setColour(Colour(0xfffffdf9).withAlpha(.60f));g.drawEllipse(face.reduced(.65f),.8f);
 auto a=start+p*(end-start);Point<float> q=cen+Point<float>(std::sin(a),-std::cos(a))*(cap.getWidth()*.36f);
 auto point=Rectangle<float>(jmax(4.f,d*.06f),jmax(4.f,d*.06f)).withCentre(q);g.setColour(lit?Colour(0xffe29a0c):Colour(0xffa99d89));g.fillEllipse(point);g.setColour(Colour(0xffffe7b0));g.drawEllipse(point,.65f);
 if(s.hasKeyboardFocus(true)){g.setColour(Colour(0xff9c711f));g.drawEllipse(circle.expanded(2),1.5f);}
}
void SoftLook::drawToggleButton(Graphics& g,ToggleButton& b,bool over,bool down){
 auto r=b.getLocalBounds().toFloat().reduced(5);auto toggle=r.removeFromLeft(48.f).withSizeKeepingCentre(43.f,23.f);
 bool on=b.getToggleState();if(on)ceramicFace(g,toggle,11.5f,true,down,over);else recessed(g,toggle,11.5f);
 auto dot=Rectangle<float>(18.5f,18.5f).withCentre({on?toggle.getRight()-11.5f:toggle.getX()+11.5f,toggle.getCentreY()});Path dp;dp.addEllipse(dot);softShadow(g,dp,.42f);g.setGradientFill(ColourGradient(Colour(0xfffffdf9),dot.getX(),dot.getY(),Colour(0xffede5d8),dot.getRight(),dot.getBottom(),false));g.fillEllipse(dot);
 g.setColour(ink);g.setFont(font(15,true));g.drawFittedText(b.getButtonText()+" "+(on?"ON":"OFF"),r.toNearestInt().reduced(7,0),Justification::centredLeft,1);
 if(b.hasKeyboardFocus(true)){g.setColour(Colour(0xff9c711f));g.drawRoundedRectangle(b.getLocalBounds().toFloat().reduced(1),7,1);}
}
void SoftLook::drawComboBox(Graphics& g,int w,int h,bool down,int,int,int,int,ComboBox& c){
 auto r=Rectangle<float>(0,0,float(w),float(h)).reduced(3,3);ceramicFace(g,r,7.f,false,down,c.isMouseOver());
 auto a=r.removeFromRight(24).getCentre();Path arrow;arrow.startNewSubPath(a.x-4,a.y-2);arrow.lineTo(a.x,a.y+2);arrow.lineTo(a.x+4,a.y-2);g.setColour(ink);g.strokePath(arrow,PathStrokeType(1.65f,PathStrokeType::curved,PathStrokeType::rounded));
 if(c.hasKeyboardFocus(true)){g.setColour(Colour(0xff9c711f));g.drawRoundedRectangle(Rectangle<float>(0,0,float(w),float(h)).reduced(1),7,1.2f);}
}
Font SoftLook::getComboBoxFont(ComboBox& c){return font(jlimit(14.f,20.f,c.getHeight()*.52f),true);}
void SoftLook::drawTickBox(Graphics& g,Component&,float x,float y,float w,float h,bool ticked,bool enabled,bool over,bool down){
 auto b=Rectangle<float>(x,y,w,h).reduced(1.f);ceramicFace(g,b,3,false,down,over);if(ticked){Path p;p.startNewSubPath(b.getX()+b.getWidth()*.22f,b.getCentreY());p.lineTo(b.getX()+b.getWidth()*.43f,b.getY()+b.getHeight()*.72f);p.lineTo(b.getX()+b.getWidth()*.80f,b.getY()+b.getHeight()*.22f);g.setColour(Colour(0xffbf7900).withAlpha(enabled?1.f:.45f));g.strokePath(p,PathStrokeType(2.f,PathStrokeType::curved,PathStrokeType::rounded));}
}
void SoftLook::fillTextEditorBackground(Graphics& g,int w,int h,TextEditor&){recessed(g,Rectangle<float>(0,0,float(w),float(h)).reduced(1),5);}
void SoftLook::drawTextEditorOutline(Graphics& g,int w,int h,TextEditor& e){if(e.hasKeyboardFocus(true)){g.setColour(Colour(0xffae781d));g.drawRoundedRectangle(Rectangle<float>(0,0,float(w),float(h)).reduced(1),5,1.3f);}}
void SoftLook::installDeviceTranslations(){
 // Only the standalone application (and its isolated test) calls this. Never mutate a DAW host's global translations.
 LocalisedStrings::setCurrentMappings(new LocalisedStrings(String::fromUTF8(R"(
"Audio device type:" = "ドライバー方式："
"Output:" = "出力："
"Input:" = "入力："
"Device:" = "音声機器："
"Test" = "テスト"
"Plays a test tone" = "テスト音を再生"
"Active output channels:" = "出力チャンネル："
"Active input channels:" = "入力チャンネル："
"Sample rate:" = "サンプルレート："
"Audio buffer size:" = "バッファーサイズ："
"<none>" = "なし"
)"),false));
}
DeviceSettingsPanel::DeviceSettingsPanel(AudioDeviceManager& manager):selector(manager,1,2,1,2,false,false,false,false){
 addAndMakeVisible(selector);addAndMakeVisible(close);close.setButtonText(String::fromUTF8("×"));close.onClick=[this]{if(onClose)onClose();};selector.setItemHeight(38);setSize(650,500);
}
void DeviceSettingsPanel::paint(Graphics& g){texture(g,getLocalBounds());g.setColour(SoftLook::ink);g.setFont(SoftLook::font(25,true));g.drawText(voice::tr("音声機器設定"),23,13,getWidth()-105,45,Justification::centredLeft);bevelDivider(g,69,22,float(getWidth()-22));}
void DeviceSettingsPanel::resized(){close.setBounds(getWidth()-66,12,48,46);selector.setBounds(getLocalBounds().withTrimmedTop(82).reduced(20,0));}
void DeviceSettingsPanel::mouseDown(const MouseEvent& e){if(e.y<70)if(auto* w=findParentComponentOfClass<DialogWindow>())dragger.startDraggingComponent(w,e);}
void DeviceSettingsPanel::mouseDrag(const MouseEvent& e){if(e.getMouseDownY()<70)if(auto* w=findParentComponentOfClass<DialogWindow>())dragger.dragComponent(w,e,nullptr);}
VoiceEditor::Control::Control(Component& parent,VoiceProcessor& p,const char* id,const char* name,bool macro){
 label.setText(voice::tr(name),dontSendNotification);label.setJustificationType(Justification::centred);label.setFont(SoftLook::font(macro?17.f:14.f,true));parent.addAndMakeVisible(label);
 slider.setColour(Slider::textBoxTextColourId,SoftLook::ink);slider.setColour(Slider::textBoxBackgroundColourId,SoftLook::bg);slider.setColour(Slider::textBoxOutlineColourId,SoftLook::shadow);slider.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);slider.setTextBoxStyle(Slider::TextBoxBelow,false,macro?82:66,macro?27:23);slider.setDoubleClickReturnValue(true,voice::def(id).initial);slider.setTextValueSuffix(juce::String(" ")+voice::def(id).unit);
 slider.setTooltip(voice::tr(name));slider.setWantsKeyboardFocus(true);parent.addAndMakeVisible(slider);
 attach=std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(p.state,id,slider);
}
void VoiceEditor::Control::setBounds(Rectangle<int> r){label.setBounds(r.removeFromTop(25));slider.setBounds(r.reduced(3,1));}
VoiceEditor::Group::Group(VoiceProcessor& p,int g):group(g){
 toggle.setButtonText(voice::tr(voice::groupNames[g]));addAndMakeVisible(toggle);toggle.onStateChange=[this]{refreshLighting();};
 for(auto& d:voice::params)if(d.group==g){if(d.toggle)attach=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(p.state,d.id,toggle);else controls.push_back(std::make_unique<Control>(*this,p,d.id,d.label,false));}
}
int VoiceEditor::Group::heightFor(int w)const{int cols=jmax(1,w/104);return 42+((int(controls.size())+cols-1)/cols)*117+10;}
void VoiceEditor::Group::paint(Graphics& g){auto b=getLocalBounds().toFloat().reduced(5);Path p;p.addRoundedRectangle(b,13);softShadow(g,p,.65f);g.setGradientFill(ColourGradient(Colour(0xfff9f4ed),b.getX(),b.getY(),Colour(0xffeee7dd),b.getRight(),b.getBottom(),false));g.fillPath(p);g.setColour(Colour(0xfffffcf6));g.drawRoundedRectangle(b.reduced(.6f),13,1.f);}
void VoiceEditor::Group::refreshLighting(){for(auto& c:controls){const bool on=toggle.getToggleState();if(bool(c->slider.getProperties().getWithDefault("voiceLit",true))!=on){c->slider.getProperties().set("voiceLit",on);c->slider.repaint();}}}
void VoiceEditor::Group::resized(){auto r=getLocalBounds().reduced(10);toggle.setBounds(r.removeFromTop(35));int cols=jmax(1,r.getWidth()/104);int w=r.getWidth()/cols;for(int i=0;i<int(controls.size());++i)controls[i]->setBounds({r.getX()+w*(i%cols),r.getY()+117*(i/cols),w,111});}
VoiceEditor::VoiceEditor(VoiceProcessor& p):AudioProcessorEditor(p),processor(p){
 setLookAndFeel(&look);setResizable(true,true);setResizeLimits(800,575,1440,1050);setSize(940,610);
 for(int c=0;c<3;++c){categoryLabels[c].setText(voice::tr(voice::categories[c]),dontSendNotification);categoryLabels[c].setFont(SoftLook::font(17,true));categoryLabels[c].setJustificationType(Justification::centredLeft);addAndMakeVisible(categoryLabels[c]);}
 for(int i=0;i<9;++i){auto& b=presetButtons[i];b.setClickingTogglesState(false);b.setWantsKeyboardFocus(true);b.onClick=[this,i]{processor.setCurrentProgram(i);refreshSlots();};addAndMakeVisible(b);}
 for(int i=0;i<6;++i)macros.push_back(std::make_unique<Control>(*this,processor,voice::macroIds[i],voice::macroNames[i],true));
 for(int i=0;i<11;++i){auto g=std::make_unique<Group>(processor,i);detailBody.addAndMakeVisible(*g);groups.push_back(std::move(g));}
 scroll.setViewedComponent(&detailBody,false);scroll.setScrollBarsShown(true,false);addChildComponent(scroll);
 addAndMakeVisible(bypass);bypass.setClickingTogglesState(true);bypassAttach=std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(p.state,"bypass",bypass);
 for(auto* b:{&detail,&save,&reset,&exportBtn,&importBtn})addAndMakeVisible(*b);addAndMakeVisible(status);status.setFont(SoftLook::font(13));status.setColour(Label::textColourId,SoftLook::muted);if(processor.isStandalone()){addAndMakeVisible(monitor);addAndMakeVisible(audioBtn);audioBtn.onClick=[this]{if(openAudioSettings)openAudioSettings();};monitor.onClick=[this]{processor.setMonitor(!processor.monitorEnabled());};}exportBtn.onClick=[this]{chooseBank(true);};importBtn.onClick=[this]{chooseBank(false);};addChildComponent(mainTab);addChildComponent(spaceTab);
 slotName.setFont(SoftLook::font(18,true));slotName.setSelectAllWhenFocused(true);slotName.setInputRestrictions(18);slotName.setTextToShowWhenEmpty(voice::tr("音色名"),SoftLook::muted);addAndMakeVisible(slotName);
 detail.onClick=[this]{setDetail(!expanded);};save.onClick=[this]{processor.saveCurrentSlot(slotName.getText());refreshSlots();};reset.onClick=[this]{processor.resetCurrentSlot();refreshSlots();};
 mainTab.onClick=[this]{space=false;layoutGroups();};spaceTab.onClick=[this]{space=true;layoutGroups();};
 refreshSlots();startTimerHz(20);resized();
}
VoiceEditor::~VoiceEditor(){stopTimer();scroll.setViewedComponent(nullptr,false);setLookAndFeel(nullptr);}
void VoiceEditor::refreshSlots(){int i=processor.selected.load();for(int n=0;n<9;++n){presetButtons[n].setButtonText(processor.getProgramName(n));presetButtons[n].setToggleState(n==i,dontSendNotification);}if(!slotName.hasKeyboardFocus(true))slotName.setText(processor.getProgramName(i),dontSendNotification);}
void VoiceEditor::setDetail(bool enable){expanded=enable;detail.setToggleState(enable,dontSendNotification);detail.setButtonText(voice::tr(enable?"詳細を閉じる":"詳細調整"));if(enable){space=processor.selected.load()>=6;setSize(getWidth(),jmax(980,getHeight()));}else if(getHeight()>650)setSize(getWidth(),610);resized();}
void VoiceEditor::timerCallback(){in=jmax(processor.dsp.inLevel.load(),in*.87f);out=jmax(processor.dsp.outLevel.load(),out*.87f);gr=processor.dsp.gainReduction.load();refreshSlots();for(auto& group:groups)group->refreshLighting();if(processor.isStandalone()){monitor.setToggleState(processor.monitorEnabled(),dontSendNotification);monitor.setButtonText(voice::tr(processor.monitorEnabled()?"試聴 ON":"試聴 OFF"));}repaint(meterIn.expanded(2));repaint(meterOut.expanded(2));}
void VoiceEditor::meter(Graphics& g,Rectangle<int> r,float val,const String& lab){
 g.setColour(SoftLook::muted);g.setFont(SoftLook::font(12,true));auto top=r.removeFromTop(17);g.drawText(lab,top.removeFromLeft(82),Justification::centredLeft);
 float d=voice::db(val);g.drawText(val>1.e-8?String(d,1)+" dB":String("-- dB"),top,Justification::centredRight);
 auto bar=r.removeFromTop(10).toFloat();recessed(g,bar,5);auto fill=bar.withWidth(bar.getWidth()*jlimit(0.f,1.f,(d+60)/60));if(fill.getWidth()>0&&d<=-.3f)outerGlow(g,fill,5,3.f);g.setColour(d>-.3f?Colour(0xffb55c35):SoftLook::accent);g.fillRoundedRectangle(fill,5);
}
void VoiceEditor::paint(Graphics& g){
 texture(g,getLocalBounds());auto r=getLocalBounds();
 g.setColour(SoftLook::ink);g.setFont(SoftLook::font(32,true));g.drawText("VOICE STUDIO",26,16,320,40,Justification::centredLeft);
 g.setFont(SoftLook::font(13));g.setColour(SoftLook::muted);g.drawText(voice::tr("ライブ配信・音声収録"),28,55,255,20,Justification::centredLeft);
 meter(g,meterIn,in,voice::tr("入力"));meter(g,meterOut,out,voice::tr("出力"));
 g.setFont(SoftLook::font(17,true));g.setColour(SoftLook::ink);g.drawText(voice::tr("声の仕上がり"),28,103,200,26,Justification::centredLeft);
 bevelDivider(g,92,28.f,float(getWidth()-28));
 bevelDivider(g,242,28.f,float(getWidth()-28));g.setColour(Colour(0xffcbbead));for(int i=1;i<3;++i){int x=24+i*(getWidth()-48)/3;g.drawVerticalLine(x,160.f,213.f);}
 g.setColour(SoftLook::ink);g.setFont(SoftLook::font(17,true));g.drawText(voice::tr("かんたん微調整"),28,253,220,28,Justification::centredLeft);
 g.setColour(SoftLook::muted);g.setFont(SoftLook::font(12));g.drawText(voice::tr("音声処理の詳細と各効果のON/OFFは詳細画面から"),250,256,getWidth()-278,20,Justification::centredRight);
 bevelDivider(g,453,28.f,float(getWidth()-28));
}
void VoiceEditor::resized(){ if(macros.size()!=6)return;
 int w=getWidth();bypass.setBounds(w-153,27,125,46);int shift=processor.isStandalone()?115:0;if(processor.isStandalone())monitor.setBounds(w-268,27,110,46);meterIn={w-465-shift,30,137,33};meterOut={w-312-shift,30,137,33};
 auto preset=Rectangle<int>(24,134,w-48,100);int gw=preset.getWidth()/3;
 for(int c=0;c<3;++c){auto rr=Rectangle<int>(preset.getX()+c*gw,preset.getY(),gw,preset.getHeight()).reduced(4,0);categoryLabels[c].setBounds(rr.removeFromTop(25).reduced(6,0));int bw=rr.getWidth()/3;for(int i=0;i<3;++i)presetButtons[c*3+i].setBounds(rr.getX()+bw*i,rr.getY(),bw,55);}
 auto knobs=Rectangle<int>(24,284,w-48,165);int kw=knobs.getWidth()/6;for(int i=0;i<6;++i)macros[i]->setBounds({knobs.getX()+i*kw,knobs.getY(),kw,knobs.getHeight()});
 auto foot=Rectangle<int>(26,470,w-52,46);reset.setBounds(foot.removeFromRight(157));save.setBounds(foot.removeFromRight(155));slotName.setBounds(foot.reduced(4,5));auto actions=Rectangle<int>(26,524,w-52,45);detail.setBounds(actions.removeFromRight(152));exportBtn.setBounds(actions.removeFromLeft(143));importBtn.setBounds(actions.removeFromLeft(143));if(processor.isStandalone())audioBtn.setBounds(actions.removeFromLeft(114));status.setBounds(actions.reduced(10,5));
 scroll.setVisible(expanded);mainTab.setVisible(expanded);spaceTab.setVisible(expanded);
 if(expanded){mainTab.setBounds(27,582,145,42);spaceTab.setBounds(174,582,190,42);scroll.setBounds(24,630,w-48,jmax(0,getHeight()-643));layoutGroups();}
}
void VoiceEditor::chooseBank(bool saving){
 chooser=std::make_unique<FileChooser>(voice::tr(saving?"設定を書き出す":"設定を読み込む"),File::getSpecialLocation(File::userDocumentsDirectory),"*.voicestudio");
 int flags=FileBrowserComponent::canSelectFiles | (saving?(FileBrowserComponent::saveMode|FileBrowserComponent::warnAboutOverwriting):FileBrowserComponent::openMode);
 auto safe=Component::SafePointer<VoiceEditor>(this);
 chooser->launchAsync(flags,[safe,saving](const FileChooser& f){
  if(!safe)return;auto path=f.getResult();if(path==File())return;
  bool ok=saving?safe->processor.exportBank(path.withFileExtension(".voicestudio")):safe->processor.importBank(path);
  safe->status.setText(voice::tr(ok?(saving?"書き出し完了":"読み込み完了"):"設定ファイルを確認してください"),dontSendNotification);
  if(ok&&!saving)safe->refreshSlots();
 });
}
void VoiceEditor::layoutGroups(){
 mainTab.setToggleState(!space,dontSendNotification);spaceTab.setToggleState(space,dontSendNotification);
 int width=jmax(200,scroll.getWidth()-16),colWidth=width/2,y=0,x=0,rowH=0;
 for(int i=0;i<11;++i){bool show=space?(i>=6&&i<=8):(i<6||i>=9);groups[i]->setVisible(show);groups[i]->refreshLighting();if(!show)continue;int h=groups[i]->heightFor(colWidth-12);groups[i]->setBounds(x==0?0:colWidth,y,colWidth-5,h);rowH=jmax(rowH,h);if(x==1){y+=rowH+5;rowH=0;x=0;}else x=1;}
 detailBody.setSize(width,y+rowH+10);scroll.setViewPosition(0,0);
}

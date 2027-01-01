#include "../src/Plugin.h"
#include "../src/Editor.h"
#include <iostream>
#include <random>
#include <stdexcept>
#include <chrono>
static int countChecks=0;
void require(bool p,const char* why){++countChecks;if(!p)throw std::runtime_error(why);}
using Params=std::array<float,voice::count>;
Params neutral(){Params p{};for(int i=0;i<voice::count;++i)p[i]=voice::params[i].toggle?0:voice::params[i].initial;return p;}
void set(Params& p,const char* k,float v){p[voice::idIndex(k)]=v;}
std::vector<float> render(Params p,float sr,int block,int samples,int toneKind,float amp=0.1f,int chans=1){
 voice::Dsp d;d.prepare(sr,block);juce::AudioBuffer<float> b(chans,block);std::mt19937 rng(123);std::uniform_real_distribution<float> noise(-1,1);std::vector<float> o;o.reserve(samples);
 for(int t=0;t<samples;t+=block){
  const int size=std::min(block,samples-t);b.setSize(chans,size,false,false,true);
  for(int n=0;n<size;++n){int i=n+t;float x=0;switch(toneKind){case 0:x=i==0?amp:0;break;case 1:x=amp*std::sin(2*voice::pi*440*i/sr);break;case 2:x=amp*noise(rng);break;case 3:x=amp*std::sin(2*voice::pi*7200*i/sr);break;case 4:x=amp*std::sin(2*voice::pi*80*i/sr);break;default:x=amp*(.55f*std::sin(2*voice::pi*180*i/sr)+.25f*std::sin(2*voice::pi*1700*i/sr)+.2f*noise(rng));}
   for(int c=0;c<chans;++c)b.setSample(c,n,x*(c?.7f:1.f));}
  d.process(b,p);for(int n=0;n<size;++n){float f=b.getSample(0,n);if(!std::isfinite(f))throw std::runtime_error("nonfinite");o.push_back(f);}
 }return o;
}
float rms(const std::vector<float>& x,int a,int end=-1){double s=0;int n=0;if(end<0)end=int(x.size());for(int i=a;i<end;++i){s+=double(x[i])*x[i];++n;}return float(std::sqrt(s/std::max(1,n)));}
float difference(const std::vector<float>& x,const std::vector<float>& y,int start){double s=0;for(int i=start;i<int(x.size());++i)s+=double(x[i]-y[i])*(x[i]-y[i]);return float(std::sqrt(s/(x.size()-start)));}
void checkEffect(const char* id,int kind,float amp,std::initializer_list<std::pair<const char*,float>> values){
 auto a=neutral(),b=a;set(b,id,1);for(auto e:values)set(b,e.first,e.second);
 auto x=render(a,48000,127,48000,kind,amp);auto y=render(b,48000,127,48000,kind,amp);
 float diff=difference(x,y,1000);std::cout<<id<<" rms difference "<<diff<<"\n";require(diff>0.00002f,id);
}
// Fake backend only: no microphone, OS audio stream, or real device is opened.
class MockAudio final:public juce::AudioIODevice {
public:
 explicit MockAudio(const juce::String& type):AudioIODevice("Synthetic device",type){}
 juce::StringArray getOutputChannelNames()override{return {"Output 1","Output 2"};}
 juce::StringArray getInputChannelNames()override{return {"Input 1","Input 2"};}
 juce::Array<double> getAvailableSampleRates()override{return {44100.,48000.,96000.};}
 juce::Array<int> getAvailableBufferSizes()override{return {128,256,512};}
 int getDefaultBufferSize()override{return 256;}
 juce::String open(const juce::BigInteger& i,const juce::BigInteger& o,double s,int n)override{ins=i;outs=o;rate=s;block=n;opened=true;return {};}
 void close()override{stop();opened=false;}
 bool isOpen()override{return opened;}
 void start(juce::AudioIODeviceCallback* c)override{callback=c;if(c)c->audioDeviceAboutToStart(this);}
 void stop()override{if(callback)callback->audioDeviceStopped();callback=nullptr;}
 bool isPlaying()override{return callback!=nullptr;}
 juce::String getLastError()override{return {};}
 int getCurrentBufferSizeSamples()override{return block;}
 double getCurrentSampleRate()override{return rate;}
 int getCurrentBitDepth()override{return 24;}
 juce::BigInteger getActiveOutputChannels()const override{return outs;}
 juce::BigInteger getActiveInputChannels()const override{return ins;}
 int getOutputLatencyInSamples()override{return 0;}
 int getInputLatencyInSamples()override{return 0;}
private:
 juce::BigInteger ins,outs;double rate=48000;int block=256;bool opened=false;juce::AudioIODeviceCallback* callback=nullptr;
};
class MockType final:public juce::AudioIODeviceType {
public:
 explicit MockType(const juce::String& n):AudioIODeviceType(n){}
 void scanForDevices()override{}
 juce::StringArray getDeviceNames(bool input=false)const override{return input?juce::StringArray{"Synthetic Mic"}:juce::StringArray{"Synthetic Output"};}
 int getDefaultDeviceIndex(bool)const override{return 0;}
 int getIndexOfDevice(juce::AudioIODevice* d,bool)const override{return d?0:-1;}
 bool hasSeparateInputsAndOutputs()const override{return true;}
 juce::AudioIODevice* createDevice(const juce::String&,const juce::String&)override{return new MockAudio(getTypeName());}
};
class MockManager final:public juce::AudioDeviceManager{
 void createAudioDeviceTypes(juce::OwnedArray<juce::AudioIODeviceType>& types) override{types.add(new MockType("Synthetic Audio"));types.add(new MockType("Synthetic ASIO"));}
};
double luminance(juce::Colour c){auto f=[](double x){x/=255.;return x<=.04045?x/12.92:std::pow((x+.055)/1.055,2.4);};return .2126*f(c.getRed())+.7152*f(c.getGreen())+.0722*f(c.getBlue());}
double contrast(juce::Colour a,juce::Colour b){auto x=luminance(a),y=luminance(b);return (std::max(x,y)+.05)/(std::min(x,y)+.05);}
void verifySettingsTheme(){
 SoftLook look;SoftLook::installDeviceTranslations();
 for(auto pair:{std::pair<int,int>{juce::ComboBox::textColourId,juce::ComboBox::backgroundColourId}, {juce::ListBox::textColourId,juce::ListBox::backgroundColourId},{juce::PopupMenu::textColourId,juce::PopupMenu::backgroundColourId},{juce::PopupMenu::highlightedTextColourId,juce::PopupMenu::highlightedBackgroundColourId},{juce::TextEditor::textColourId,juce::TextEditor::backgroundColourId},{juce::TextEditor::highlightedTextColourId,juce::TextEditor::highlightColourId}}){
  auto ratio=contrast(look.findColour(pair.first),look.findColour(pair.second));require(ratio>=4.5,"dialog text contrast");std::cout<<"Theme text contrast "<<ratio<<"\n";
 }
 require(contrast(SoftLook::ink,SoftLook::accent)>=4.5,"active amber text contrast");
 MockManager manager;auto error=manager.initialise(2,2,nullptr,true);require(error.isEmpty()&&manager.getCurrentAudioDevice()!=nullptr,"mock audio selector initialized");require(manager.getCurrentAudioDeviceType()=="Synthetic Audio","no real device used");
 DeviceSettingsPanel parent(manager);parent.setLookAndFeel(&look);parent.setSize(650,500);
 int boxes=0,lists=0,japaneseLabels=0;
 std::function<void(juce::Component&)> audit=[&](juce::Component& c){
  if(auto* label=dynamic_cast<juce::Label*>(&c)){auto t=label->getText();if(t.contains(juce::String::fromUTF8("チャンネル"))||t.contains(juce::String::fromUTF8("レート"))||t.contains(juce::String::fromUTF8("方式"))||t.contains(juce::String::fromUTF8("バッファー"))){++japaneseLabels;require(look.getLabelFont(*label).getTypefaceName()=="Yu Gothic UI","Japanese device caption font");}}
  if(auto* cb=dynamic_cast<juce::ComboBox*>(&c)){++boxes;require(contrast(cb->findColour(juce::ComboBox::textColourId,true),cb->findColour(juce::ComboBox::backgroundColourId,true))>=4.5,"live device combo contrast");}
  if(auto* list=dynamic_cast<juce::ListBox*>(&c)){++lists;require(contrast(list->findColour(juce::ListBox::textColourId,true),list->findColour(juce::ListBox::backgroundColourId,true))>=4.5,"live channel list contrast");}
  for(int i=0;i<c.getNumChildComponents();++i)audit(*c.getChildComponent(i));
 };
 audit(parent);require(boxes>=4&&lists>=2,"device configuration UI controls");require(japaneseLabels>=5,"localized device labels");std::cout<<"Synthetic selector: "<<boxes<<" dropdowns "<<lists<<" channel lists\n";
 if(auto out=juce::SystemStats::getEnvironmentVariable("VOICE_STUDIO_PREVIEWS","");out.isNotEmpty()){
  juce::File f(out);f.createDirectory();juce::FileOutputStream st(f.getChildFile("audio-settings.png"));if(st.openedOk()){st.setPosition(0);st.truncate();juce::PNGImageFormat png;require(png.writeImageToStream(parent.createComponentSnapshot(parent.getLocalBounds()),st),"selector preview");}
 }
 parent.setLookAndFeel(nullptr);manager.closeAudioDevice();juce::LocalisedStrings::setCurrentMappings(nullptr);
}

int main(int argc,char** argv){
 try{
  juce::ScopedJuceInitialiser_GUI gui;verifySettingsTheme();
  for(auto sr:{44100.f,48000.f,96000.f}){
   auto p=neutral();auto imp=render(p,sr,127,4096,0,.5f);
   int latency=512+int(sr*.003f);require(std::abs(imp[latency]-.5f)<.0001f,"neutral latency alignment");
   auto nr=p;set(nr,"nr_on",1);set(nr,"nr",0);
   auto a=render(p,sr,127,8192,1,.18f);auto b=render(nr,sr,127,8192,1,.18f);require(difference(a,b,latency+512)<.001f,"FFT identity at zero reduction");
   auto all=p;for(int i=0;i<voice::count;++i)if(voice::params[i].toggle&&voice::params[i].group>=0)all[i]=1;
   for(int size:{64,127,512}){auto x=render(all,sr,size,8192,5,.25f,2);require(rms(x,latency+1024)>.00001f,"fullchain output");}
  }
  checkEffect("gate_on",1,.001f,{{"gate_thr",-33},{"gate_range",30}});
  checkEffect("eq_on",4,.1f,{{"eq_hp",180}});
  checkEffect("comp_on",1,.65f,{{"comp_amount",100},{"comp_thr",-32},{"comp_ratio",5}});
  checkEffect("deess_on",3,.2f,{{"deess",100},{"deess_thr",-42}});
  checkEffect("sat_on",1,.55f,{{"sat",100},{"sat_drive",12}});
  checkEffect("chorus_on",1,.2f,{{"chorus_mix",55},{"chorus_depth",8}});
  checkEffect("delay_on",1,.2f,{{"delay_mix",50},{"delay_fb",40}});
  checkEffect("reverb_on",1,.2f,{{"reverb_mix",50},{"reverb_room",75}});
  checkEffect("gain_on",1,.15f,{{"gain",6}});
  checkEffect("limit_on",1,.9f,{{"limit_ceiling",-6}});
  auto off=neutral(),on=off;set(on,"nr_on",1);set(on,"nr",100);
  auto a=render(off,48000,127,144000,2,.02f);auto b=render(on,48000,127,144000,2,.02f);
  float ratio=rms(b,100000)/rms(a,100000);std::cout<<"NR stationary noise ratio "<<ratio<<"\n";require(ratio<.93f&&ratio>.06f,"NR effective in quiet noise");
  auto limit=neutral();set(limit,"limit_on",1);set(limit,"limit_ceiling",-6);auto loud=render(limit,48000,128,48000,1,3);float m=0;for(float f:loud)m=std::max(m,std::abs(f));require(m<=voice::gainDb(-6)+.0001f,"sample peak ceiling");
  VoiceProcessor p;for(int i=0;i<9;++i){p.setCurrentProgram(i);require(p.getCurrentProgram()==i,"slot selection");require(p.getProgramName(i).isNotEmpty(),"slot name");}
  p.setCurrentProgram(3);voice::setValue(p.state,"gain",-4);p.saveCurrentSlot("Custom");p.setCurrentProgram(1);p.setCurrentProgram(3);require(std::abs(p.state.getRawParameterValue("gain")->load()+4)<.02f,"slot saved and recalled");
  juce::MemoryBlock blob;p.getStateInformation(blob);VoiceProcessor q;q.setStateInformation(blob.getData(),int(blob.getSize()));require(q.getCurrentProgram()==3&&q.getProgramName(3)=="Custom","slot state restored");require(std::abs(q.state.getRawParameterValue("gain")->load()+4)<.02f,"parameter restored");
  q.prepareToPlay(48000,127);juce::AudioBuffer<float> invalid(2,127);invalid.clear();invalid.setSample(0,5,std::numeric_limits<float>::quiet_NaN());invalid.setSample(1,7,std::numeric_limits<float>::infinity());juce::MidiBuffer midi;q.processBlock(invalid,midi);for(int c=0;c<2;++c)for(int i=0;i<127;++i)require(std::isfinite(invalid.getSample(c,i)),"nonfinite input sanitised");
  // Verify standalone startup mute, ramp and stop, without opening a real device.
  juce::AudioProcessor::setTypeOfNextNewPlugin(juce::AudioProcessor::wrapperType_Standalone);
  VoiceProcessor standalone;juce::AudioProcessor::setTypeOfNextNewPlugin(juce::AudioProcessor::wrapperType_Undefined);require(standalone.isStandalone(),"standalone mode");
  standalone.prepareToPlay(48000,128);require(!standalone.monitorEnabled(),"standalone default mute");
  juce::AudioBuffer<float> sb(2,128);juce::MidiBuffer sm;float peak=0;
  auto drive=[&](int blocks){float p=0;for(int n=0;n<blocks;++n){for(int c=0;c<2;++c)for(int j=0;j<128;++j)sb.setSample(c,j,.2f*std::sin(2*voice::pi*440*(n*128+j)/48000));standalone.processBlock(sb,sm);p=std::max(p,sb.getMagnitude(0,128));}return p;};
  require(drive(12)==0,"standalone muted output");standalone.setMonitor(true);require(drive(30)>.001f,"standalone audible after arming");standalone.setMonitor(false);require(drive(1)==0,"standalone emergency mute");
  auto bank=juce::File::getSpecialLocation(juce::File::tempDirectory).getNonexistentChildFile("VoiceStudioSyntheticTest",".voicestudio",false);
  require(q.exportBank(bank),"bank exported");VoiceProcessor import;require(import.importBank(bank),"bank imported");require(import.getProgramName(3)=="Custom"&&std::abs(import.state.getRawParameterValue("gain")->load()+4)<.02f,"bank round trip");
  // Only this unique synthetic test output is cleaned up.
  require(bank.deleteFile(),"test file cleanup");
  if(auto out=juce::SystemStats::getEnvironmentVariable("VOICE_STUDIO_PREVIEWS","");out.isNotEmpty()){
   juce::File dir(out);dir.createDirectory();std::unique_ptr<juce::AudioProcessorEditor> e(standalone.createEditor());auto* ve=dynamic_cast<VoiceEditor*>(e.get());
   auto snap=[&](const char* name){juce::PNGImageFormat png;juce::FileOutputStream st(dir.getChildFile(name));if(st.openedOk()){st.setPosition(0);st.truncate();auto img=e->createComponentSnapshot(e->getLocalBounds());require(png.writeImageToStream(img,st),"preview write");}};
   standalone.setCurrentProgram(0);ve->refreshSlots();e->resized();snap("standalone.png");ve->setDetail(true);snap("detail.png");ve->setDetail(false);standalone.setCurrentProgram(8);ve->refreshSlots();ve->setDetail(true);snap("space.png");
   // Also verify the host editor remains visually intact without standalone-only controls.
   e.reset(q.createEditor());ve=dynamic_cast<VoiceEditor*>(e.get());q.setCurrentProgram(0);ve->refreshSlots();e->resized();snap("main.png");
  }
  if(argc>1){
   juce::File plugin(juce::String::fromUTF8(argv[1]));require(plugin.exists(),"VST3 bundle exists");
   juce::AudioPluginFormatManager manager;manager.addDefaultFormats();
   juce::OwnedArray<juce::PluginDescription> types;for(auto* f:manager.getFormats())if(f->getName()=="VST3")f->findAllTypesForFile(types,plugin.getFullPathName());
   require(types.size()==1,"VST3 enumeration");juce::String error;auto inst=manager.createPluginInstance(*types[0],48000,128,error);require(inst!=nullptr,"VST3 instance");
   inst->prepareToPlay(48000,128);require(inst->getLatencySamples()==656,"host latency");juce::AudioBuffer<float> b(2,128);b.clear();juce::MidiBuffer mi;for(int n=0;n<20;++n)inst->processBlock(b,mi);for(int c=0;c<2;++c)for(int n=0;n<128;++n)require(std::isfinite(b.getSample(c,n)),"host output finite");inst->releaseResources();
  }
  // Local synthetic text-to-speech fixture, optional; no microphone or external recordings.
  if(auto file=juce::SystemStats::getEnvironmentVariable("VOICE_STUDIO_SPEECH_FIXTURE","");file.isNotEmpty()){
   juce::AudioFormatManager fm;fm.registerBasicFormats();std::unique_ptr<juce::AudioFormatReader> rd(fm.createReaderFor(juce::File(file)));
   require(rd!=nullptr&&rd->lengthInSamples>0&&rd->lengthInSamples<rd->sampleRate*60,"speech fixture readable");
   juce::AudioBuffer<float> source(1,int(rd->lengthInSamples));rd->read(&source,0,source.getNumSamples(),0,true,false);
   const int pre=48000,end=pre+int(source.getNumSamples()*48000/rd->sampleRate),post=24000,latency=656;
   std::vector<float> ref(end+post+latency),noisy(ref.size());float inputPeak=source.getMagnitude(0,source.getNumSamples());
   for(int i=pre;i<end;i++){double pos=(i-pre)*rd->sampleRate/48000;auto a=std::min(source.getNumSamples()-1,int(pos)),b=std::min(source.getNumSamples()-1,a+1);float mix=float(pos-a);ref[i]=(source.getSample(0,a)*(1-mix)+source.getSample(0,b)*mix)*.25f/std::max(inputPeak,.01f);}
   std::mt19937 gen(4321);std::uniform_real_distribution<float> nd(-.023f,.023f);for(int i=0;i<int(noisy.size());++i)noisy[i]=ref[i]+nd(gen)+.006f*std::sin(2*voice::pi*120*i/48000);
   auto processVector=[&](float level){voice::Dsp d;d.prepare(48000,128);auto pp=neutral();set(pp,"nr_on",1);set(pp,"nr",level);juce::AudioBuffer<float> b(1,128);std::vector<float> out(noisy.size());for(int i=0;i<int(out.size());i+=128){int n=std::min(128,int(out.size())-i);b.setSize(1,n,false,false,true);for(int j=0;j<n;j++)b.setSample(0,j,noisy[i+j]);d.process(b,pp);for(int j=0;j<n;j++)out[i+j]=b.getSample(0,j);}return out;};
   auto un=processVector(0),filtered=processVector(65);
   double cleanE=0,e0=0,e1=0,quiet0=0,quiet1=0;float prePeak=0;
   for(int i=12000;i<pre;i++){quiet0+=un[i+latency]*un[i+latency];quiet1+=filtered[i+latency]*filtered[i+latency];}
   for(int i=pre;i<end;i++){cleanE+=ref[i]*ref[i];e0+=std::pow(un[i+latency]-ref[i],2);e1+=std::pow(filtered[i+latency]-ref[i],2);prePeak=std::max(prePeak,std::abs(filtered[i+latency]));}
   float snr0=float(10*std::log10(cleanE/e0)),snr1=float(10*std::log10(cleanE/e1)),quiet=float(10*std::log10(quiet1/quiet0));
   std::cout<<"Synthetic speech SNR base "<<snr0<<" dB, NR "<<snr1<<" dB, change "<<snr1-snr0<<" dB; quiet "<<quiet<<" dB; peak "<<prePeak<<"\n";
   require(quiet<-1,"stationary noise reduction on speech fixture");require(snr1>snr0-.5f,"speech fixture no material SNR regression");require(prePeak>.04f,"speech retained");
  }
  // Processing-time measurement with all 11 modules active, stereo at 48 kHz.
  {
   voice::Dsp d;d.prepare(48000,128);auto pp=neutral();for(int i=0;i<voice::count;++i)if(voice::params[i].toggle&&voice::params[i].group>=0)pp[i]=1;
   juce::AudioBuffer<float> b(2,128);std::vector<double> timings;timings.reserve(1875);
   for(int i=0;i<1875;++i){for(int n=0;n<128;++n)for(int c=0;c<2;++c)b.setSample(c,n,.15f*std::sin(2*voice::pi*180*(n+128*i)/48000));auto start=std::chrono::steady_clock::now();d.process(b,pp);timings.push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count());}
   std::sort(timings.begin(),timings.end());std::cout<<"All modules stereo 48k/128, process p50 "<<timings[timings.size()/2]<<" ms p95 "<<timings[size_t(.95*timings.size())]<<" ms max "<<timings.back()<<" ms; block 2.667 ms\n";require(timings[size_t(.95*timings.size())]<2.667,"p95 below block duration on test PC");
  }

  std::cout<<"PASS checks="<<countChecks<<"\n";return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<" checks="<<countChecks<<"\n";return 1;}
}

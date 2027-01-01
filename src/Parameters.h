#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <string_view>
namespace voice {
struct ParamDef { const char* id; const char* label; int group; float min,max,initial,step; const char* unit; bool toggle=false; };
inline constexpr std::array<const char*,11> groupNames={"ノイズリダクション","ソフトゲート","イコライザー","コンプレッサー","ディエッサー","サチュレーター","コーラス","ディレイ","リバーブ","ゲイン","リミッター"};
inline constexpr ParamDef params[] = {
{"nr_on","ノイズリダクション",0,0,1,1,1,"",true},{"nr","低減量",0,0,100,35,1,"%"},
{"gate_on","ソフトゲート",1,0,1,1,1,"",true},{"gate_thr","しきい値",1,-75,-20,-52,0.5f,"dB"},{"gate_range","減衰量",1,0,60,18,1,"dB"},{"gate_attack","アタック",1,1,40,8,1,"ms"},{"gate_release","リリース",1,30,600,160,1,"ms"},
{"eq_on","イコライザー",2,0,1,1,1,"",true},{"eq_hp","低域カット",2,25,220,75,1,"Hz"},{"eq_low","低域",2,-9,9,0,0.1f,"dB"},{"eq_mid","中域",2,-9,9,0,0.1f,"dB"},{"eq_midfreq","中域周波数",2,250,5000,1400,1,"Hz"},{"eq_high","明るさ",2,-9,9,1,0.1f,"dB"},
{"comp_on","コンプレッサー",3,0,1,1,1,"",true},{"comp_amount","音量安定",3,0,100,35,1,"%"},{"comp_thr","しきい値",3,-45,-5,-22,0.5f,"dB"},{"comp_ratio","圧縮比",3,1,8,3,0.1f,":1"},{"comp_attack","アタック",3,1,80,15,1,"ms"},{"comp_release","リリース",3,30,800,150,1,"ms"},{"comp_makeup","補正ゲイン",3,-6,9,1,0.1f,"dB"},
{"deess_on","ディエッサー",4,0,1,1,1,"",true},{"deess","歯擦音抑制",4,0,100,30,1,"%"},{"deess_freq","検出周波数",4,2500,10000,6000,10,"Hz"},{"deess_thr","しきい値",4,-50,-8,-30,0.5f,"dB"},{"deess_release","リリース",4,20,250,80,1,"ms"},
{"sat_on","サチュレーター",5,0,1,1,1,"",true},{"sat","厚み",5,0,100,12,1,"%"},{"sat_drive","ドライブ",5,0,18,4,0.1f,"dB"},
{"chorus_on","コーラス",6,0,1,0,1,"",true},{"chorus_mix","混合量",6,0,60,20,1,"%"},{"chorus_rate","周期",6,0.1f,3,0.7f,0.01f,"Hz"},{"chorus_depth","深さ",6,0.1f,9,3,0.1f,"ms"},
{"delay_on","ディレイ",7,0,1,0,1,"",true},{"delay_mix","混合量",7,0,60,15,1,"%"},{"delay_ms","時間",7,20,1500,250,1,"ms"},{"delay_fb","繰り返し",7,0,65,22,1,"%"},
{"reverb_on","リバーブ",8,0,1,0,1,"",true},{"reverb_mix","混合量",8,0,60,20,1,"%"},{"reverb_room","空間サイズ",8,0,95,45,1,"%"},{"reverb_damp","吸音",8,0,100,50,1,"%"},
{"gain_on","ゲイン",9,0,1,1,1,"",true},{"gain","出力音量",9,-24,12,0,0.1f,"dB"},
{"limit_on","リミッター",10,0,1,1,1,"",true},{"limit_ceiling","出力上限",10,-12,-0.1f,-1,0.1f,"dB"},{"limit_release","リリース",10,30,300,95,1,"ms"},
{"bypass","原音比較",-1,0,1,0,1,"",true}};
inline constexpr int count=int(std::size(params));
inline const ParamDef& def(const char* id){ for(auto& p:params) if(std::string_view(p.id)==id) return p; jassertfalse; return params[0]; }
inline juce::String tr(const char* x){return juce::String::fromUTF8(x);}
inline juce::AudioProcessorValueTreeState::ParameterLayout layout(){
 juce::AudioProcessorValueTreeState::ParameterLayout out;
 for(auto& p:params){
  if(p.toggle)out.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID(p.id,1),tr(p.label),p.initial>0.5f));
  else out.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID(p.id,1),tr(p.label),juce::NormalisableRange<float>(p.min,p.max,p.step),p.initial,juce::AudioParameterFloatAttributes().withLabel(p.unit)));
 }
 return out;
}
inline constexpr std::array<const char*,9> presetNames={"自然","明瞭","落ち着き","自然","聞き取り","力強さ","ナチュラル","広がり","残響"};
inline constexpr std::array<const char*,3> categories={"雑談","実況","歌・演出"};
inline constexpr const char* macroIds[]={"nr","deess","eq_high","sat","comp_amount","gain"};
inline constexpr const char* macroNames[]={"ノイズ除去","歯擦音","明るさ","厚み","音量安定","出力音量"};
inline void setValue(juce::AudioProcessorValueTreeState& state,const char* id,float v){
 if(auto* p=state.getParameter(id)){p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(v));p->endChangeGesture();}
}
inline void factory(juce::AudioProcessorValueTreeState& state,int i){
 i=juce::jlimit(0,8,i);
 for(auto& p:params) if(p.group>=0) setValue(state,p.id,p.initial);
 auto set=[&](const char* k,float v){setValue(state,k,v);};
 switch(i){
 case 1: set("nr",45);set("eq_high",3);set("eq_mid",1.5f);set("comp_amount",45);set("deess",40);break;
 case 2: set("eq_low",2);set("eq_high",-1.5f);set("sat",20);set("comp_amount",43);break;
 case 3: set("nr",48);set("gate_thr",-48);set("comp_amount",48);set("eq_hp",90);break;
 case 4: set("nr",55);set("eq_high",3.8f);set("eq_mid",2);set("comp_amount",62);set("deess",48);break;
 case 5: set("nr",42);set("eq_low",2);set("eq_mid",1.2f);set("sat",30);set("comp_amount",65);set("gain",-1);break;
 case 6: set("nr",15);set("gate_range",8);set("comp_amount",24);set("deess",25);set("reverb_on",1);set("reverb_mix",9);break;
 case 7: set("nr",18);set("gate_range",8);set("comp_amount",30);set("chorus_on",1);set("chorus_mix",16);set("reverb_on",1);set("reverb_mix",14);break;
 case 8: set("nr",15);set("gate_range",7);set("comp_amount",30);set("delay_on",1);set("delay_mix",13);set("delay_ms",310);set("reverb_on",1);set("reverb_mix",24);set("reverb_room",63);break;
 default: break;
 }
}
}

#pragma once
#include "Parameters.h"
#include <juce_dsp/juce_dsp.h>
#include <complex>
#include <cmath>
#include <vector>
namespace voice {
inline constexpr float pi=3.14159265358979323846f;
inline constexpr int idIndex(std::string_view s){ for(int i=0;i<count;++i)if(params[i].id==s)return i;return -1; }
inline float clean(float x){ return std::isfinite(x)?juce::jlimit(-8.0f,8.0f,x):0.0f; }
inline float gainDb(float d){return std::pow(10.0f,d*.05f);}
inline float db(float x){return 20.0f*std::log10(std::max(x,1.e-9f));}
inline float smoothing(float ms,float sr){return std::exp(-1.0f/(std::max(0.1f,ms)*.001f*sr));}
inline float approach(float v,float target,float coef){return target+(v-target)*coef;}
struct Biquad {
 struct C {float b0=1,b1=0,b2=0,a1=0,a2=0;};
 C now{},target{}; float z1=0,z2=0;
 enum Type {HP, LowShelf, Peak, HighShelf};
 static C calc(Type type,float fs,float f,float d,float q=.7071f){
   f=juce::jlimit(10.f,fs*.45f,f); auto w=2*pi*f/fs; auto c=std::cos(w),s=std::sin(w); auto A=std::pow(10.f,d/40.f);
   float b0,b1,b2,a0,a1,a2; const auto alpha=s/(2*q);
   if(type==HP){ b0=(1+c)*.5f;b1=-(1+c);b2=b0;a0=1+alpha;a1=-2*c;a2=1-alpha;}
   else if(type==Peak){b0=1+alpha*A;b1=-2*c;b2=1-alpha*A;a0=1+alpha/A;a1=-2*c;a2=1-alpha/A;}
   else {
     const auto beta=2*std::sqrt(A)*s*.70710678f;
     if(type==LowShelf){b0=A*((A+1)-(A-1)*c+beta);b1=2*A*((A-1)-(A+1)*c);b2=A*((A+1)-(A-1)*c-beta);a0=(A+1)+(A-1)*c+beta;a1=-2*((A-1)+(A+1)*c);a2=(A+1)+(A-1)*c-beta;}
     else {b0=A*((A+1)+(A-1)*c+beta);b1=-2*A*((A-1)+(A+1)*c);b2=A*((A+1)+(A-1)*c-beta);a0=(A+1)-(A-1)*c+beta;a1=2*((A-1)-(A+1)*c);a2=(A+1)-(A-1)*c-beta;}
   }
   return {b0/a0,b1/a0,b2/a0,a1/a0,a2/a0};
 }
 float process(float x){
  now.b0+=.005f*(target.b0-now.b0);now.b1+=.005f*(target.b1-now.b1);now.b2+=.005f*(target.b2-now.b2);now.a1+=.005f*(target.a1-now.a1);now.a2+=.005f*(target.a2-now.a2);
  float y=now.b0*x+z1; z1=now.b1*x-now.a1*y+z2; z2=now.b2*x-now.a2*y;
  if(!std::isfinite(y)||!std::isfinite(z1)||!std::isfinite(z2)){z1=z2=0;return 0;}return y;
 }
};
class SpectralNR {
public:
 static constexpr int N=512,H=128;
 void reset(){
  in.fill(0); dry.fill(0); ola.fill(0); noise.fill(1.e-5f); mask.fill(1); pos=outPos=hop=0;
  for(int i=0;i<N;++i)window[i]=std::sqrt(std::max(0.f,.5f-.5f*std::cos(2*pi*i/N)));
 }
 float process(float x,float amount,float active){
  const float delayed=dry[pos];dry[pos]=x;in[pos]=x;pos=(pos+1)%N;
  const float result=ola[outPos];ola[outPos]=0;outPos=(outPos+1)%(2*N);
  if(++hop>=H){hop=0;frame(amount);}
  return delayed+(result-delayed)*active;
 }
private:
 void frame(float amount){
  float e=0;
  for(int i=0;i<N;i++){float v=in[(pos+i)%N];e+=v*v;time[i]={v*window[i],0};}
  const float quiet=std::sqrt(e/N);
  fft.perform(time.data(),spec.data(),false);
  float strength=juce::jlimit(0.f,1.f,amount*.01f);
  for(int k=0;k<=N/2;++k){
   float p=std::norm(spec[k]);
   // Noise-only frames adapt quickly; speech-like frames update cautiously.
   float alpha=p<noise[k] ? .92f : (quiet<.035f ? .96f : (p<noise[k]*3.f?.995f:.9997f));
   noise[k]=std::max(1.e-9f,approach(noise[k],p,alpha));
   float g=std::sqrt(std::max(.035f,1.f-2.5f*noise[k]/std::max(p,1.e-9f)));
   float target=1.f-strength*(1.f-std::max(.16f,g));
   mask[k]=approach(mask[k],target,target<mask[k]?.46f:.67f);
   spec[k]*=mask[k];
   if(k>0&&k<N/2)spec[N-k]*=mask[k];
  }
  fft.perform(spec.data(),time.data(),true);
  for(int i=0;i<N;++i)ola[(outPos+i)%(2*N)]+=time[i].real()*window[i]*.5f;
 }
 juce::dsp::FFT fft{9};
 std::array<std::complex<float>,N> time{},spec{};
 std::array<float,N> in{},dry{},window{};
 std::array<float,2*N> ola{};
 std::array<float,N/2+1> noise{},mask{};
 int pos=0,outPos=0,hop=0;
};
class Ring {
 std::vector<float> data; size_t pos=0;
public:
 void reset(size_t n){data.assign(std::max(size_t(4),n),0.f);pos=0;}
 float read(float delay)const{
  float d=juce::jlimit(1.f,float(data.size()-2),delay);
  const auto i=size_t(d);float frac=d-i;
  size_t a=(pos+data.size()-i)%data.size(),b=(a+data.size()-1)%data.size();return data[a]+(data[b]-data[a])*frac;
 }
 void put(float x){data[pos]=x;if(++pos>=data.size())pos=0;}
};
struct Channel {
 SpectralNR nr;std::array<Biquad,4> eq{};Ring chorus,delay,lim,dry;
 float lowDe=0;
 void prepare(float sr,int latency,int look){
  nr.reset();eq={};chorus.reset(size_t(sr*.1f)+8);delay.reset(size_t(sr*2)+8);lim.reset(size_t(look)+4);dry.reset(size_t(latency)+4);lowDe=0;
 }
};
class Dsp {
public:
 void prepare(float rate,int maxBlock){
  juce::ignoreUnused(maxBlock);sr=std::max(8000.f,rate);look=std::max(1,int(sr*.003f));latency=SpectralNR::N+look;
  for(auto& c:ch)c.prepare(sr,latency,look);
  reverb.setSampleRate(sr);reverb.reset();gateEnv=compEnv=deEnv=0;gateGain=compGain=limitGain=1;phase=0;
  for(int i=0;i<count;++i)smooth[i]=params[i].initial;
  initial=true;
 }
 int delaySamples()const{return latency;}
 void process(juce::AudioBuffer<float>& buffer,const std::array<float,count>& raw){
  juce::ScopedNoDenormals dn;
  auto channels=juce::jmin(2,buffer.getNumChannels()); if(channels<1)return;
  std::array<float,count> target;
  for(int i=0;i<count;++i)target[i]=std::isfinite(raw[i])?juce::jlimit(params[i].min,params[i].max,raw[i]):params[i].initial;
  if(initial){smooth=target;initial=false;}
  auto t=[&](std::string_view id){return target[size_t(idIndex(id))];};
  auto v=[&](std::string_view id){return smooth[size_t(idIndex(id))];};
  for(auto& c:ch){
   c.eq[0].target=Biquad::calc(Biquad::HP,sr,t("eq_hp"),0);
   c.eq[1].target=Biquad::calc(Biquad::LowShelf,sr,180,t("eq_low"));
   c.eq[2].target=Biquad::calc(Biquad::Peak,sr,t("eq_midfreq"),t("eq_mid"),.8f);
   c.eq[3].target=Biquad::calc(Biquad::HighShelf,sr,4200,t("eq_high"));
  }
  juce::Reverb::Parameters rp; rp.roomSize=t("reverb_room")*.01f;rp.damping=t("reverb_damp")*.01f;rp.width=1;rp.wetLevel=.333333f;rp.dryLevel=0;rp.freezeMode=0;reverb.setParameters(rp);
  float peakIn=0,peakOut=0; const float paramCoef=smoothing(20,sr);
  const float gateAttack=smoothing(t("gate_attack"),sr), gateRelease=smoothing(t("gate_release"),sr);
  const float compAttack=smoothing(t("comp_attack"),sr),compRelease=smoothing(t("comp_release"),sr);
  const float deRelease=smoothing(t("deess_release"),sr),deAttack=smoothing(2,sr),limitRelease=smoothing(t("limit_release"),sr);
  const float deAlpha=std::exp(-2*pi*juce::jlimit(100.f,sr*.45f,t("deess_freq"))/sr);
  auto write=buffer.getArrayOfWritePointers();
  for(int n=0;n<buffer.getNumSamples();++n){
   for(int i=0;i<count;++i)smooth[i]=approach(smooth[i],target[i],paramCoef);
   float x[2]{},orig[2]{},hi[2]{},maxAbs=0;
   for(int c=0;c<channels;++c){
    const float input=clean(write[c][n]);peakIn=std::max(peakIn,std::abs(input));
    auto& st=ch[c];orig[c]=st.dry.read(float(latency));st.dry.put(input);
    x[c]=st.nr.process(input,v("nr"),v("nr_on"));maxAbs=std::max(maxAbs,std::abs(x[c]));
   }
   gateEnv=approach(gateEnv,maxAbs,maxAbs>gateEnv?gateAttack:gateRelease);
   const auto deficit=std::max(0.f,v("gate_thr")-db(gateEnv));
   const float gateTarget=gainDb(-std::min(v("gate_range"),deficit*1.7f));
   gateGain=approach(gateGain,gateTarget,gateTarget>gateGain?gateAttack:gateRelease);
   maxAbs=0;
   for(int c=0;c<channels;++c){
    x[c]*=1+(gateGain-1)*v("gate_on");
    float y=x[c];for(auto& f:ch[c].eq)y=f.process(y);x[c]+=v("eq_on")*(y-x[c]);
    maxAbs=std::max(maxAbs,std::abs(x[c]));
   }
   const float power=maxAbs*maxAbs;
   compEnv=approach(compEnv,power,power>compEnv?compAttack:compRelease);
   const float level=db(std::sqrt(std::max(compEnv,1.e-15f)));
   const float above=level-v("comp_thr"),knee=6.f;
   const float compressed=above<-knee/2?0:(above>knee/2?above:std::pow(above+knee/2,2)/(2*knee));
   float compTarget=gainDb(-compressed*(1.f-1.f/v("comp_ratio"))*v("comp_amount")*.01f);
   compGain=approach(compGain,compTarget,compTarget<compGain?compAttack:compRelease);
   float highPeak=0;
   for(int c=0;c<channels;++c){
    x[c]*=1+v("comp_on")*(compGain*gainDb(v("comp_makeup")*v("comp_amount")*.01f)-1);
    auto& st=ch[c];st.lowDe=approach(st.lowDe,x[c],deAlpha);hi[c]=x[c]-st.lowDe;highPeak=std::max(highPeak,std::abs(hi[c]));
   }
   deEnv=approach(deEnv,highPeak,highPeak>deEnv?deAttack:deRelease);
   const float deGain=gainDb(-std::min(16.f,std::max(0.f,db(deEnv)-v("deess_thr"))*.75f)*v("deess")*.01f);
   for(int c=0;c<channels;++c){
    x[c]-=hi[c]*(1-deGain)*v("deess_on");
    const float drive=gainDb(v("sat_drive"));float sat=std::tanh(x[c]*drive)/std::max(1.f,drive*.8f);
    x[c]+=v("sat_on")*v("sat")*.01f*(sat-x[c]);
    auto& st=ch[c];float chorusDelay=sr*.001f*(16+v("chorus_depth")*std::sin(phase+(c?pi*.5f:0)));
    float chorus=st.chorus.read(chorusDelay);st.chorus.put(x[c]);x[c]+=v("chorus_on")*v("chorus_mix")*.01f*(chorus-x[c]);
    float d=st.delay.read(sr*.001f*v("delay_ms"));st.delay.put(clean(x[c]+d*v("delay_fb")*.01f*v("delay_on")));x[c]+=d*v("delay_mix")*.01f*v("delay_on");
   }
   phase+=2*pi*v("chorus_rate")/sr;if(phase>2*pi)phase-=2*pi;
   float wetL=x[0],wetR=channels==2?x[1]:x[0];
   if(channels==2)reverb.processStereo(&wetL,&wetR,1);else reverb.processMono(&wetL,1);
   x[0]+=wetL*v("reverb_mix")*.01f*v("reverb_on");if(channels==2)x[1]+=wetR*v("reverb_mix")*.01f*v("reverb_on");
   float maxPeak=0;
   for(int c=0;c<channels;++c){x[c]*=gainDb(v("gain")*v("gain_on"));maxPeak=std::max(maxPeak,std::abs(x[c]));}
   const float ceil=gainDb(v("limit_ceiling"));
   float desired=std::min(1.f,ceil/std::max(maxPeak,1.e-9f));limitGain=desired<limitGain?desired:approach(limitGain,desired,limitRelease);
   for(int c=0;c<channels;++c){
    auto& st=ch[c];float delayed=st.lim.read(float(look));st.lim.put(clean(x[c]));
    float limited=juce::jlimit(-ceil,ceil,delayed*limitGain);
    float processed=delayed+(limited-delayed)*v("limit_on");
    float y=processed+(orig[c]-processed)*v("bypass");write[c][n]=clean(y);peakOut=std::max(peakOut,std::abs(write[c][n]));
   }
  }
  inLevel.store(peakIn);outLevel.store(peakOut);gainReduction.store(-db(std::max(limitGain*compGain,1.e-5f)));
 }
 std::atomic<float> inLevel{0},outLevel{0},gainReduction{0};
private:
 std::array<Channel,2> ch{};
 std::array<float,count> smooth{};
 juce::Reverb reverb;
 float sr=48000,phase=0,gateEnv=0,gateGain=1,compEnv=0,compGain=1,deEnv=0,limitGain=1;
 int look=144,latency=656;bool initial=true;
};
}

#pragma once
#include "kmath.h"
#include <vector>
enum Snd{ S_M16,S_AK,S_RPK,S_M60,S_FAR,S_BOOM,S_BOOMFAR,S_MAGOUT,S_MAGIN,S_BOLT,S_DRY,S_STEP0,S_STEP1,S_STEP2,S_STEPW,S_CRACK,S_WHIZ,S_DIRT,S_METAL,S_WOOD,S_FLESH,S_HIT,S_KILL,S_PIN,S_BOUNCE,S_RADIO,S_HURT,S_HEART,S_UI,S_UIOK,S_WAVE,S_CLEAR,S_SWISH,S_CASE,S_REVIVE,S_M14,S_M1D,S_PING,S_CARB,S_RR,S_FIRE,S_CLICK,S_TANK,S_TGUN,S_ROCKET,S_CLANG,S_HUEY,S_JEEP,S_COUNT };
struct Audio{ bool init(); void shutdown(); void play(int s,float vol=1,float pitch=1); void play3(int s,V3 p,float vol=1,float pitch=1,bool muffled=false); void listener(V3 p,float yaw){lp=p;ly=yaw;} void setVolume(float v){master=v;} void music(float m){musicT=m;} void ring(float a){ringA=std::max(ringA,a);} void duck(float d){duckT=d;} void mix(int16_t*out,int frames); void build();
 private: struct Voice{const std::vector<int16_t>*b=nullptr;double pos=0;float rate=1,l=0,r=0,lp=1,z=0;int delay=0;}; Voice v[48]; std::vector<int16_t> bank[S_COUNT],wind,mus; // 16-bit at half scale: the mixer has the same headroom as before for half the memory
  size_t wp=0,mp=0; V3 lp;float ly=0,master=.8f,musicT=0,musicA=0,ringA=0,ringP=0,duckT=0,duckA=0; u32 dev=0; void start(int s,float l,float r,float rate,float lpf,int delay); };

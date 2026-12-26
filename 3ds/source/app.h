#pragma once
#include <stddef.h>
#include <3ds.h>
#include <citro3d.h>
#include <tex3ds.h>
#include "game.h"
#ifdef NEW3DS
constexpr bool N3=true; constexpr int DYN=16000,MAXP_=480,VOICES=22;
#else
constexpr bool N3=false; constexpr int DYN=48000 /* room for the slow, safe way of drawing men and rifles too */,MAXP_=320,VOICES=12;
#endif
#define LUSH (!fastGfx) /* the photographed surfaces, on both consoles */
#define HI (N3&&!fastGfx) /* the fine art is loaded */
struct Opt{ u32 magic; float sens; u8 invY,assist,diff,fog,dist,grass,sixty,vol,music,aa,stereo,film,squad,crouchHold; u8 camp,meter; int best[T_OPEN]; int bestJ[T_OPEN]; u8 campJ,cpp,pad_[2]; }; extern Opt opt;
struct View{ V3 eye; float yaw=0,pitch=0,roll=0,fov=52; bool gun=false; bool letter=false; float shake=0; };
enum{ SN_M16,SN_AK,SN_M60,SN_M14,SN_M1D,SN_CARB,SN_FAR,SN_BOOM,SN_BOOMFAR,SN_MAGOUT,SN_MAGIN,SN_BOLT,SN_DRY,SN_STEP0,SN_STEP1,SN_STEP2,SN_CRACK,SN_WHIZ,SN_DIRT,SN_FLESH,SN_HIT,SN_KILL,SN_PIN,SN_BOUNCE,SN_RADIO,SN_HURT,SN_HEART,SN_UI,SN_UIOK,SN_WAVE,SN_CLEAR,SN_FIRE,SN_CLICK,SN_PING,SN_PLANE,SN_COUGH,SN_WIND,SN_MUS };
// sound (core 1)
bool sndInit(); void sndExit(); void play(int s,float vol=1,float pitch=1,float pan=0); void play3(int s,const V3&p,float vol=1,float pitch=1); void sndListen(const V3&p,float yaw); void sndLoops(float wind,float music,float fire); void sndVolume(float sfx,float mus); extern const char*sndHow; extern volatile u32 sndTicks;
// picture
enum{ P_SKY=1,P_FAR=2,P_GROUND=4,P_BUILD=8,P_WIRE=16,P_TREES=32,P_GRASS=64,P_PEOPLE=128,P_FX=256,P_GUN=512,P_FOG=1024,P_TEXT=2048,P_ALL=4095 }; extern u32 parts,plainB; // what to draw; what to draw the cautious way
extern int probeAt; void bootSay(const char*s); void gpuFile(const char*s); extern const char*PROBE[14];
extern bool fastGfx; extern int aaCap; bool gfxQuality(bool fast,int id,Map&m); bool gfxStart(); void gfxStop(); bool gfxMap(int id,Map&m); void gfxFree(); void gfxTargets(); u8*loadFile(const char*f,size_t*n,bool linear);
struct Fx{ void reset(); void events(Game&g,u32&seen,const View&v); void step(float dt,const Map&m,const V3&eye); void war(float dt,int map,float yaw); void add(u8 k,const V3&p,const V3&v,float s0,float s1,float T,u32 col,float g=0,bool glow=false,float drag=0); int n=0; float shake=0,flash=0,hurt=0,hurtA=0,hit=0; bool hitHead=false; float hitYaw=0; }; extern Fx fx;
bool frameBegin(); void scene(Game&g,const View&v,float dt); bool topUI(int eye); bool bottomUI(); void frameEnd(); extern float qLod; extern int statTris,statDraws;
u32 rgba(float r,float g,float b,float a=1); void rect(float x,float y,float w,float h,u32 c); void grad(float x,float y,float w,float h,u32 a,u32 b,bool vert); void tri(float x0,float y0,float x1,float y1,float x2,float y2,u32 c); float text(int f,float x,float y,const char*s,u32 c,int al=0,float sc=1); float textW(int f,const char*s,float sc=1); void gunPic(int w,float x,float y,float sc,u32 c); void pic(float x,float y,float w,float h,float sx,float sy,float sw,float sh,u32 c=0xFFFFFFFF,float rot=0); void plate(int k,float x,float y,float w,float h,u32 c=0xFFFFFFFF); extern int gfxAlt; /* 0 the first maps, 1 the jungle ones */ bool project(const V3&p,float&x,float&y); void flush2D();
// local wireless, up to four consoles
struct NetPeer{ char name[24]; u8 players,map; }; /* four people; the squad needs no radio */ extern NetPeer found[8]; extern int foundN; bool netInit(); void netExit(); bool netHost(int map,bool squad); void netInfo(int map,bool started); int netScan(); bool netJoin(int k); void netLeave(); int netPlayers(); int netSlot(); bool netLost(); void netSend(int to,const void*b,int n); int netRecv(void*b,int cap,int&from); extern const char*netErr; const char*netName(int slot);
extern int vramSwaps;
extern const char*loadStep; /* what was being read when something went wrong */
// the Circle Pad Pro. state: 0 off, 1 looking for it, 2 there
void cppUse(bool on); int cppState(); u32 cppKeys(); void cppStick(float&x,float&y);
extern int picLevel;
/* where the program is, for the watchdog of the test build */ extern volatile const char*mark; extern volatile u32 beat; extern bool noAA;
float sndLoad();

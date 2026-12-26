// The Circle Pad Pro: a second Circle Pad, ZL, ZR and an R of its own, for the original consoles. It talks over infrared, through the system's ir:USER service.
// A small thread looks for it, reads the calibration it carries, and then asks for its state over and over. The game only ever reads two words, so a slow or missing pad can not hold a frame up.
// What the pad expects to hear was learned from Red Viper (github.com/skyfloogle/red-viper) and the Azahar emulator; the code here is this project's own.
#include "app.h"
#include <malloc.h>
#include <string.h>
#include <initializer_list>
#ifndef NEW3DS
constexpr u32 MEM=0x1000,IN_N=160,IN_BYTES=2000,OUT_N=32,OUT_BYTES=512; constexpr s64 MS=1000000;
struct Slot{ u32 at,size; };
struct Shared{ u32 errIn,errOut; u8 status,trying,role,machine,connected,network,ready,x; volatile u32 first,last,count,y; Slot slot[IN_N]; u8 data[IN_BYTES]; }; static_assert(offsetof(Shared,first)==16&&offsetof(Shared,slot)==32&&sizeof(Shared)<=MEM,"laid out by the system");
static Handle srv,mem,quit,evIn,evLink; static Shared*sh; static Thread th; static volatile u32 state,keys,stick;

static u8 crc(u8 c,u8 b){ c^=b; for(int k=0;k<8;k++)c=c&0x80?c<<1^7:c<<1; return c; }
static Result ask(u32 head,std::initializer_list<u32> a={},Handle*out=nullptr){ u32*c=getThreadCommandBuffer(); *c++=head; for(u32 q:a)*c++=q; c=getThreadCommandBuffer(); Result r=svcSendSyncRequest(srv); if(R_SUCCEEDED(r))r=c[1]; if(out)*out=R_SUCCEEDED(r)?c[3]:0; return r; }
static Result say(const void*p,u32 n){ return ask(IPC_MakeHeader(0xD,1,2),{n,IPC_Desc_StaticBuffer(n,0),(u32)p}); }

static bool linkOpen(){ if(R_FAILED(ask(IPC_MakeHeader(0x18,6,2),{MEM,IN_BYTES+IN_N*8,IN_N,OUT_BYTES+OUT_N*8,OUT_N,4,0,mem})))return false; ask(IPC_MakeHeader(0xC,0,0),{},&evLink); ask(IPC_MakeHeader(0xA,0,0),{},&evIn); return evLink&&evIn; }
static void linkClose(){ state=state?1:0; keys=0;stick=0; ask(IPC_MakeHeader(9,0,0));ask(IPC_MakeHeader(3,0,0));ask(IPC_MakeHeader(4,0,0));ask(IPC_MakeHeader(2,0,0)); if(evLink)svcCloseHandle(evLink);if(evIn)svcCloseHandle(evIn);evLink=evIn=0; }

// take the oldest packet out of the ring: A5, network, length in one byte or two, what was said, checksum. Gives the length of what was said, or 0 if it arrived damaged
static u32 take(u8*o,u32 cap){ const Slot s=sh->slot[sh->first%IN_N]; u32 got=0; auto at=[&](u32 k){return sh->data[(s.at+k)%IN_BYTES];};
  if(s.size>=5&&s.size<=IN_BYTES){ u8 c=0; for(u32 k=0;k<s.size;k++)c=crc(c,at(k)); const bool two=at(2)&0x40; const u32 h=two?4:3,n=two?(at(2)&0x3Fu)<<8|at(3):at(2)&0x3Fu; if(!c&&at(0)==0xA5&&h+n+1==s.size&&n<=cap){ for(u32 k=0;k<n;k++)o[k]=at(h+k); got=n; } }
  ask(IPC_MakeHeader(0x19,1,0),{1}); return got; }

enum{ GOT,LOST,LEAVE };
static int wait(Handle e,s64 ms){ Handle h[2]={quit,e}; s32 k=-1; const Result r=svcWaitSynchronizationN(&k,h,2,false,ms*MS); return R_FAILED(r)||R_DESCRIPTION(r)==RD_TIMEOUT?LOST:k==0?LEAVE:GOT; }
// say something until the right kind of answer comes back
static int talk(const void*q,u32 qn,u8*a,u32 an,u8 kind){ for(int tries=0;tries<5;tries++){ if(R_FAILED(say(q,qn))){ if(wait(quit,10)!=LOST)return LEAVE; continue; } const int w=wait(evIn,40); if(w==LEAVE)return LEAVE; if(w==LOST)continue; bool ok=false; u8 t[80]; for(u32 left=IN_N;left&&sh->count;left--)if(take(t,sizeof t)==an&&t[0]==kind){memcpy(a,t,an);ok=true;} if(ok)return GOT; } return LOST; }

struct Cal{ int x=0x800,y=0x800; float sx=.57f,sy=.57f; }; // what a pad without readable numbers of its own gets
static int calibrate(Cal&c){ static const u16 AT[2]={0,0x400}; bool heard=false; for(u16 at:AT){ const u8 q[6]={2,100,(u8)at,(u8)(at>>8),0x40,0}; u8 a[5+64]; const int r=talk(q,6,a,sizeof a,0x11); if(r==LEAVE)return r; if(r==LOST)continue; heard=true;
    for(int k=0;k<4;k++){ const u8*p=a+5+k*16; u8 s=0; for(int j=0;j<15;j++)s=crc(s,p[j]); if(s!=p[15])continue; float f[2]; memcpy(f,p+4,8); if(!(f[0]>.1f&&f[0]<4&&f[1]>.1f&&f[1]<4))continue; c.x=p[1]|(p[2]&15)<<8;c.y=p[2]>>4|p[3]<<4;c.sx=f[0];c.sy=f[1]; return GOT; } } return heard?GOT:LOST; }

static void run(void*){ for(;;){ int w=LOST; if(linkOpen())for(int k=0;k<4&&w==LOST;k++){ ask(IPC_MakeHeader(6,1,0),{1}); w=wait(evLink,14); if(w==LOST)ask(IPC_MakeHeader(9,0,0)); }
    Cal c; if(w==GOT)w=calibrate(c);
    if(w==GOT){ while(sh->status==2){ static const u8 q[3]={1,0x20,0x87}; u8 a[6]; w=talk(q,3,a,6,0x10); if(w!=GOT)break; const int x=a[1]|(a[2]&15)<<8,y=a[2]>>4|a[3]<<4; auto f=[](float v){return (u32)(u16)(s16)(v<-160?-160:v>160?160:v);}; stick=f((x-c.x)*c.sx/8)|f((y-c.y)*c.sy/8)<<16; keys=(a[4]&0x20?0:KEY_ZL)|(a[4]&0x40?0:KEY_ZR)|(a[4]&0x80?0:KEY_R); state=2; } }
    linkClose(); if(w==LEAVE||wait(quit,1000)!=LOST)return; } }

static void drop(){ if(th){svcSignalEvent(quit);threadJoin(th,U64_MAX);threadFree(th);th=nullptr;} if(quit)svcCloseHandle(quit);if(mem)svcCloseHandle(mem);if(srv)svcCloseHandle(srv);quit=mem=srv=0;free(sh);sh=nullptr;state=0;keys=stick=0; }
void cppUse(bool on){ static bool was=false; if(on==was)return; was=on; if(!on){drop();return;}
  sh=(Shared*)memalign(0x1000,MEM); if(!sh)return; memset(sh,0,MEM); state=1;
  if(R_FAILED(srvGetServiceHandle(&srv,"ir:USER"))||R_FAILED(svcCreateMemoryBlock(&mem,(u32)sh,MEM,MEMPERM_READ,MEMPERM_READWRITE))||R_FAILED(svcCreateEvent(&quit,RESET_STICKY))||!(th=threadCreate(run,nullptr,0x1000,0x28,-2,false)))drop(); }
int cppState(){ return state; } u32 cppKeys(){ return keys; } void cppStick(float&x,float&y){ const u32 s=stick; x=(s16)s/146.f; y=(s16)(s>>16)/146.f; }
#else
void cppUse(bool){} int cppState(){return 0;} u32 cppKeys(){return 0;} void cppStick(float&x,float&y){x=y=0;}
#endif

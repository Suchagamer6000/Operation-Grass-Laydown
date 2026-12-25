#pragma once
#include "sim.h"
#include "online.h"
#include <string>
#include <vector>
// One player hosts, up to 7 join: over the same Wi-Fi, or from anywhere with a join code (online.h). UDP, host-authoritative enemies and health,
// each player's own movement and shooting is instant on their machine. Every datagram is hashed and bounds-checked.
constexpr int NET_PORT=19830;
struct Found{ std::string name,ip; int port,players,small,mode,started; float age; };
struct Buf{ std::vector<u8> b; size_t r=0; bool bad=false; void u8_(int v){b.push_back((u8)v);} void u16_(int v){u8_(v);u8_(v>>8);} void i32(int v){u16_(v);u16_(v>>16);} void f(float v){u32 x;memcpy_(&x,&v);i32((int)x);} void cm(float v){u16_((int)clampf(v*100,-32767,32767));} void v3(V3 v){cm(v.x);cm(v.y);cm(v.z);} void str(const std::string&s){int n=(int)std::min<size_t>(s.size(),15);u8_(n);for(int k=0;k<n;k++)u8_(s[k]);}
  int g8(){if(r>=b.size()){bad=true;return 0;}return b[r++];} int g16(){int a=g8();return a|(g8()<<8);} int g32(){int a=g16();return a|(int)((u32)g16()<<16);} float gf(){u32 x=(u32)g32();float v;memcpy_(&v,&x);if(!(v==v)||fabsf(v)>1e7f){bad=true;return 0;}return v;} float gcm(){return (int16_t)g16()*.01f;} V3 g3(){float x=gcm(),y=gcm(),z=gcm();return{x,y,z};} std::string gs(){int n=g8();std::string s;if(n>15)bad=true;for(int k=0;k<n&&!bad;k++){int c=g8();s+=(c<32||c>126)?'?':(char)c;}return s;}
  static void memcpy_(void*a,const void*c){for(int k=0;k<4;k++)((u8*)a)[k]=((const u8*)c)[k];} };
struct Net{
  enum Role{OFF,HOST,CLIENT}; Role role=OFF; int slot=0; bool started=false,accepted=false; std::string error,myName; int cfgSmall=0,cfgMode=1,cfgDiff=1; std::vector<Found> found; std::string names[MAXP]; float ping=0; int fakeLoss=0,fuzz=0; bool online=false; /* reachable from outside */ JoinCode mine; /* the code to give away */ std::shared_ptr<Router> router; float onlineT=0; std::string status()const; bool letIn(const std::string&code); bool hostOnline(const std::string&name,int small,int mode,int diff,int port=NET_PORT); void testStun(u32 ip,int port){tsIp=ip;tsPort=port;} void stunNow(){stunT=0;}
  bool host(const std::string&name,int small,int mode,int diff,int port=NET_PORT); bool join(const std::string&ip,const std::string&name,int port=NET_PORT); void leave(); void browse(bool on); void browseTick(float dt);
  void hostTick(Sim*sim,const std::vector<Ev>&evs,float dt); void clientTick(Sim*sim,std::vector<Ev>&incoming,const std::vector<Ev>&mine,float dt); int count()const; std::vector<std::string> localIps()const; unsigned long long sent=0,recvd=0;
 private:
  struct Addr{u32 ip=0;u16 port=0;bool operator==(const Addr&o)const{return ip==o.ip&&port==o.port;}}; struct Peer{bool on=false;Addr a;float quiet=0;std::vector<Ev> out;int outBase=1;int inSeq=0;std::vector<Ev> fast;int echo=0;}; Peer peer[MAXP]; Peer srv; long long sock=-1,bsock=-1; float sendT=0,rosterT=0,joinT=0,brT=0,clock=0; int tick=0; std::vector<float> lastSeen; struct Snap{float t;V3 p;float yaw,pitch,st;}; std::vector<std::vector<Snap>> hist; float offs=0;bool haveOff=false; int armTick=0; bool open(long long&s,int port,bool bc); void send(long long s,Addr a,Buf&b); bool recv(long long s,Addr&a,Buf&b); void putEv(Buf&b,const Ev&e); Ev getEv(Buf&b); void putRel(Buf&b,Peer&p,int room); void getRel(Buf&b,Peer&p,std::vector<Ev>&o); std::vector<Ev> claimsQ; u32 key=0; float stunT=0; u8 stunId[12]={}; u32 tsIp=0;int tsPort=0; struct Punch{Addr a;float t=0,next=0;}; std::vector<Punch> punch; int badJoins=0; float badT=0; void onlineTick(float dt); };

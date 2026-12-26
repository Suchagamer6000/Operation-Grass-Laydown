// The fight itself. Knows nothing about the 3DS, so it can be tested on a PC. No allocations after load().
#pragma once
#include "vec.h"
#include "format.h"
constexpr int MAXP=4,MAXF=9,MAXE=90,MAXU=MAXF+MAXE,MAXEV=96,MAXNADE=10; // four people at most, nine on our side (the big number is only for Saigon), ninety attackers (48 on the hills)
enum{ T_KESTREL,T_BIRDDOG,T_SAIGON,T_ROAD,T_OUTSKIRT,T_SPARROW,T_COUNT }; constexpr int T_OPEN=3; /* the first three are free play and wireless; the rest are the campaign, in order */ enum{ ST_ADVANCE,ST_FIRE,ST_ASSAULT };
struct Weapon{ const char*name,*note; float dmg,cd; bool autom; int mag,reserve; float hip,aim,climb,reload,zoom,sy,sz,muzzle,muzzleY; bool scope; }; extern const Weapon WPN[GN_COUNT];
struct Input{ float mx=0,mz=0,yaw=0,pitch=0; bool fire=false,firePress=false,ads=false,reload=false,use=false,useHold=false,nade=false; bool crouch=false; };
struct Unit{ u8 used,alive,down,human,type,state,gen,wpn; V3 p; float yaw,pitch,hp,speed,phase,crouch,kick,flinch,vy; // crouch 0..1
  int ammo,reserve,nades,kills,score; float cd,reloadT,ads,bloom,regen,bleed,revive,sprint; // people
  float think,stT,burstT,supp,sight,moveYaw,nadeT; int burst,target,post; bool patrol,aim; int wp; V3 goal,np; float nyaw; s16 stA[GN_COUNT],stR[GN_COUNT]; bool see,ground; };
enum{ EV_SHOT,EV_HIT,EV_BLOOD,EV_BOOM,EV_HURT,EV_KILL,EV_WAVE,EV_CLEAR,EV_NADE,EV_RELOAD,EV_DOWN,EV_UP,EV_OVER,EV_WIN,EV_PICK,EV_REFILL,EV_DRY,EV_STEP,EV_FLARE };
struct Ev{ u8 t,a,b,c; V3 p,q; u32 seq; }; // a who, b detail
struct Body{ V3 p; float yaw,t; u8 type,kind,on,who; }; struct Nade{ V3 p,v; float t; u8 on,from; };
struct Map{ MapHdr h; u8*blob=nullptr; const VWorld*v,*tv,*fv,*gv; const u16*i,*ti,*fi,*gi; const MChunk*ch,*tc; const u32*gch; const MBox*box; const MCard*card; const MPt*post,*rack,*fire,*crate; const u16*hm; const u8*nav; bool parse(u8*data,size_t n);
  float height(float x,float z)const; V3 normal(float x,float z)const; };
struct Hit{ float t; V3 n; u8 mat; bool any; };
struct Game{ Map m; int mapId=0,diff=1,me=0,humans=1; bool host=true,squad=false; Unit u[MAXU]; Ev ev[MAXEV]; u32 evN=0; Body body[40]; int bodyN=0,bodyMax=16; Nade nade[MAXNADE]; Rng rng{7}; float time=0; int wave=0; float interT=8; bool inter=true,over=false,won=false,endless=false; int toSpawn=0,left=0; float spawnT=0; int dir=0; float threat[4]={}; float dirT=0; float overT=0;
  u16*dist=nullptr,*distB=nullptr,*queue=nullptr; int qh=0,qt=0; bool bfs=false; float flowT=0; int frame=0; u16 grid[17][17]; u16 bucket[1600]; bool bigBudget=false; int maxAtt=60; bool dry=false; bool rich=false; /* New 3DS: more men, more of them, mortars and flares */ u8 fall=0; /* staged scenes: 1 everybody runs for the rally point, 2 everybody holds still */ V3 rally; float flare=0,flareT=9,mortT=0,holdT=0; int stage()const{return mapId>=T_ROAD?mapId-T_ROAD+1:0;} bool road()const{return mapId>=T_SAIGON;} // Saigon: the most attackers this console (or the weakest one in the game) can draw; dry = nobody is sending ammunition any more
 
  bool alloc(); void start(int map,int diff,bool squad,int humans,int me,bool host); void tick(float dt); void stepPlayer(int i,const Input&in,float dt); void tickClient(float dt);
  void emit(u8 t,u8 a,u8 b,V3 p={},V3 q={},u8 c=0); Hit ray(const V3&o,const V3&d,float tm)const; bool los(const V3&a,const V3&b)const; bool spot(const V3&eye,const Unit&t)const; bool blocked(float x,float z)const; void move(Unit&a,float dx,float dz,float r); void damage(int t,float d,int from,bool head,const V3&src); int pick(const V3&o,const V3&d,float tm,float&t,bool&head)const; void explode(const V3&p,int from,float rad,float pow);
  void giveWeapon(Unit&a,int w,bool keep); int canUse(const Unit&a,int&idx)const; float eyeH(const Unit&a)const{return a.down?.45f:lerp(1.62f,1.02f,a.crouch);} int alive()const; int sector(const V3&p)const; Input bot(int i,float dt);
  // hits a guest claims, sent to the host until acknowledged
  struct Claim{u8 id,gen,dmg,head;u8 seq;}; Claim claim[32]; int claimN=0; u8 claimSeq=0;
 private: void enemy(int i,float dt); void friendAI(int i,float dt); void director(float dt); void spawn(); void flow(); void fireAt(int i,int t,float dt); void die(Unit&a,int id,bool head,const V3&src); };
extern int mapAlt; const char* bulletin(int map,int wave); extern const char*MAPNAME[T_COUNT],*SECT[4]; const char*friendName(int map,int k); int saigonWave(int wave,int diff); int stageWave(int stage,int wave,int diff,bool rich); extern const int LASTWAVE[4]; int compass(int map); /* quarter turns between the map's front and north */
// ---- wireless packets
constexpr int PK_MAX=1400; int packHost(Game&g,u8*b,const u8 ack[MAXP]); bool readHost(Game&g,const u8*b,int n,u32&lastEv,u8&ack); int packGuest(const Game&g,u8*b,bool big); bool readGuest(Game&g,int slot,const u8*b,int n,u8&ack);

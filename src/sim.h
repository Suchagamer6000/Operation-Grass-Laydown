#pragma once
#include "world.h"
#include <string>
#include <deque>
enum Kind:u8{ K_RIFLE,K_ASSAULT,K_GUNNER,K_GRENADIER };
enum AiState:u8{ A_MOVE,A_TOCOVER,A_COVER,A_FIGHT,A_SEARCH };
constexpr int MAXP=8,FIRST_SQUAD=8,NSQUAD=4,NALLY=32,FIRST_ENEMY=40,MAXS=130,MAXC=36; // slots: 0-7 players, 8.. squad (4 men, up to 32 in the campaign), 40.. enemies
enum{ W_M16,W_AK,W_RPD,W_M60,W_M14,W_M1D,W_M2C,W_BAZ,W_LAW,W_COUNT,W_RR,W_SBJ,W_TGUN,W_TMG }; // also the order of the gun models
struct WeaponDef{ const char*name; float dmg,cd; bool automatic; int mag,reserve; float hip,aim,climb; float reload,reloadDry,zoom; float sightY,sightZ,muzzle,muzzleY; bool scope; };
extern const WeaponDef WEAPONS[W_COUNT]; inline bool isTube(int k){return k==W_BAZ||k==W_LAW;}
// armour, for Operation Grass Steel
enum{ TK_T54,TK_PT76,TK_BTR,TK_COUNT }; constexpr int MAXT=14; struct TankDef{ const char*name; float hp,hl,hw,hh,top,speed,stand,trate,reload,pow,rad,ty,tz,barrel; }; extern const TankDef TANKS[TK_COUNT];
struct Tank{ bool used=false,alive=false,popped=false; u8 type=0,gen=0,st=0; V3 pos,last,np; float yaw=0,tur=0,pit=0,hp=1,spd=0,trk=1,gunCd=5,mgCd=0,aimT=0,seenT=99,think=0,stT=0,hold=16,deathT=0,kick=0,flinch=0,phase=0,jam=0,spotted=99,nyaw=0,ntur=0; int target=-1,burst=0,sector=0,step=0,close=0; std::vector<V3> path; size_t pi=0; };
struct Rocket{ V3 p,v; int from; u8 kind; float t; }; // kind 1 LAW, 2 Super Bazooka, 3 M40
struct Input{ bool firePress=false; float mx=0,mz=0,yaw=0,pitch=0; bool fire=false,ads=false,sprint=false,jump=false,reload=false,use=false,nade=false,melee=false; int stance=-1; };
struct Soldier{
  bool used=false,alive=false,down=false,human=false; u8 team=0,kind=0,gen=0; V3 pos,vel; float yaw=0,pitch=0,stance=0; u8 stanceT=0; float hp=100; bool ground=true;
  int ammo=30,reserve=210,nades=3; float fireCd=0,reloadT=0,reloadLen=0,ads=0,sprint=0,bloom=0,kick=0,regenT=0,bleed=0,revive=0,phase=0,moveYaw=0,meleeT=0,cookT=-1,deathT=0; V3 deathImp; bool deathHead=false,use=false,firing=false,autoFire=true; u8 weapon=W_M16; int stAmmo[W_COUNT]={30,30,100,100,20,8,30,1,1},stRes[W_COUNT]={210,90,100,100,80,40,120,8,5}; int mg=-1; float heat=0; bool hot=false;
  // brain
  u8 state=A_MOVE; float stT=0,stDur=3,think=0,burstCd=0,suppress=0,sightT=0,aware=0,seenT=99,nadeCd=8,barkCd=0,repath=0,stuckT=0,aimErrY=0,aimErrP=0; int target=-1,burst=0,sector=0,post=-1,wp=0,reviving=-1; bool patrol=false,peek=true,atPost=false; V3 lastKnown,goal,lastPos,coverDir; std::vector<V3> path; size_t pi=0; float spotted=99; u32 own=0; u8 prim=W_M16,at=0; bool empty=false; // campaign: guns carried; launcher man's tube; out of rounds
  char name[16]={}; int kills=0,downs=0,score=0,shots=0,hits=0,heads=0; float ping=0;
  float eyeH()const{ return down?.42f:stance<1?1.62f+(1.06f-1.62f)*stance:1.06f+(.36f-1.06f)*(stance-1); } V3 eye()const{return{pos.x,pos.y+eyeH(),pos.z};} float height()const{return down?.5f:stance<1?1.78f-.55f*stance:1.23f-.70f*(stance-1);}
  bool up()const{return used&&alive&&!down;}
};
enum EvT:u8{ EV_SHOT,EV_HIT,EV_HURT,EV_BOOM,EV_NADE,EV_LINE,EV_WAVE,EV_DOWN,EV_REVIVED,EV_RELOAD,EV_BARREL,EV_OVER,EV_KILL,EV_JOIN,EV_LEFT,EV_MELEE,EV_REFILL,EV_PING,EV_ROCKET,EV_TANK,EV_CIV,EV_CUE };
// people trying to get out of the way of all this
struct Civ{ bool used=false,alive=false; u8 look=0; V3 pos,vel; float yaw=0,phase=0,speed=4,hp=40,deathT=0,rep=0,size=1; std::vector<V3> path; size_t pi=0; };
struct Ev{ u8 t=0; u8 a=255,b=255; int i=0; V3 p,q; };
enum LineT{ LN_CONTACT,LN_SHIFT,LN_RELOAD,LN_KILL,LN_DOWN,LN_REVIVE,LN_CLEAR,LN_WAVE,LN_NADE,LN_HEAVY,LN_PATROLOK,LN_LOWAMMO,LN_COUNT };
const char* lineText(int ty,int sp,int va,int sec,int kind=0); extern const char* SECTOR[4]; extern const char* SQUADNAMES[4]; const char* bulletinFlags(int map,int w); const char* bulletin(int w,bool steel=false);
struct Nade{ V3 p,v; float t; int from; bool live; float rot; };
struct Sim{
  World*w=nullptr; bool host=true; int mode=0; int diff=1; int me=0; std::vector<Soldier> s; std::vector<Ev> ev; std::vector<Nade> nades; std::vector<float> barrelHp; Rng rng{99}; float time=0;
  int wave=0; bool inter=true; float interT=10; int toSpawn=0,waveTotal=0,killed=0; float spawnT=0; int mainSector=0; bool shifted=false; float weights[4]={1,0,0,0}; bool over=false; float overT=0; float vis=110; float survived=0; float threat[4]={}; float dirT=0,quietT=0,huntT=0; int searchI=0; int rockets=6,rocketsB=10; int cue=0,failWhy=0,saved=0,lost=0,civLeft=0; bool dry=false; float civT=0,tailT=0,civShotT=-9; int civShots=0; /* times the player has fired on the people he is there for */ Civ civ[MAXC]; Tank tk[MAXT]; std::vector<Rocket> rk;
  void start(World*w,int mode,int diff,bool host); void addPlayer(int slot,const char*name); void removePlayer(int slot); void takeWeapon(Soldier&a,int w); void tick(float dt); void clientTick(float dt);
  void stepPlayer(int i,const Input&in,float dt); Input bot(int i,float dt);
  void applyClaim(int from,int target,float dmg,bool head,V3 dir,int gen); void explode(V3 p,int from,float power=170,float rad=7.5f,int at=0); void throwNade(int from,V3 p,V3 v,float fuse);
  int alive(int team)const; int humans()const; int sectorOf(V3 p)const; void noise(int i,V3 o,V3 d); bool canDown()const; void emit(u8 t,int a,int b,int i,V3 p={},V3 q={});
  void hurt(int t,float d,int from,V3 dir,bool head,V3 src);
  std::vector<std::pair<int,std::pair<float,bool>>> claims; // client side: hits to report to the host
 int traceTank(V3 o,V3 d,float tmax,float&t)const; float tankDist(const Tank&t,V3 p)const; void pushTanks(V3&p,float r)const; int tanksAlive()const; void fireRocket(int from,V3 p,V3 v,int kind); int tankFor(int i,float R)const; V3 lead(V3 o,const Tank&t,float speed)const; void stepRockets(float dt);
 void shoot(int i,V3 o,V3 d,float dmg,int weapon);
 static const char* campName(int k); static const char* campBulletin(int cam,int w); static const char* campLine(int ty,int sp,int va); static int campWaveSize(int cam,int w); static constexpr int CIV_LIMIT=20; bool allEmpty(const Soldier&a)const;
 private:
  void campStart(); void campWaves(float dt); void campSpawn(); void civTick(float dt); int traceCiv(V3 o,V3 d,float tm,float&t)const;  public: void civHurt(int k,float d,int from); private:  int allySlots()const{return w->cam?NALLY:NSQUAD;}
  void hitTank(int k,int at,V3 p,int from); void spawnTank(); void tankAI(int k,float dt); void steelWaves(float dt); void endWave(float rest);
  void stepNades(float dt); int traceSoldier(V3 o,V3 d,float tmax,int skip,int team,float&t,bool&head)const; void damageBarrel(int k,float d,int from);
  void enemyAI(int i,float dt); void squadAI(int i,float dt); void director(); void spawnEnemy(); void see(int i,float dt); bool follow(Soldier&a,float speed,float dt); void go(Soldier&a,V3 g); void aimAt(Soldier&a,V3 p,float rate,float dt); void face(Soldier&a,float yaw,float pitch,float rate,float dt); void aiFire(int i,float dt); void aiMove(Soldier&a,V3 wish,float dt); void say(int who,int type,int sector=0); float conceal(const Soldier&t)const; bool pickCover(int i,V3 threat,float maxd);
  float lineCd=0; Ev lastLine;
};

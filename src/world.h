#pragma once
#include "stamps.h"
struct Box{ V3 mn,mx; u8 mat; u8 flags; }; // material uses Layer ids
enum{ BX_PEN=1, BX_NOBULLET=2, BX_NOMOVE=4, BX_OCC=8, BX_RAGGED=16 }; // penetrable (wood/tin), ignored by bullets, ignored by feet, good occluder, broken outline (never hide things behind it)
struct Hit{ float t=1e30f; V3 p,n; int box=-1; u8 mat=L_GRASS; bool any=false; };
enum Cover0:u8{ G_NONE,G_GRASS,G_WHEAT };
struct CoverPt{ V3 p; V3 dir; float h; };        // dir points from the soldier towards the cover
struct Post{ V3 p; V3 dir; int sector; };        // defence position behind the perimeter
struct Chunk{ V3 mn{1e9f,1e9f,1e9f},mx{-1e9f,-1e9f,-1e9f}; u32 so=0,sn=0,co=0,cn=0,dO=0,dn=0; }; // index ranges: solid + alpha-tested + small clutter
struct TreeI{ V3 p; float s; int kind; };
struct World{
  bool small=false,steel=false,tanks=false; int jg=0; /* 1..3: the jungle, January 1973 */ int cam=0; /* 1..3: the Saigon campaign's Outskirt, Urban Chaos, Palace */ int size=384; int mapId()const{return jg?jg+5:cam?cam+2:steel?2:small?1:0;} V3 rally{0,0,4}; std::vector<Post> espawn,tspawn; std::vector<V3> tgoal,cspawn; V3 cgoal,helipad; float tlane=38; float half=192; float hx=25,hz=20; u32 seed=1983;
  std::vector<Box> boxes; std::vector<float> blk; std::vector<std::vector<int>> cell; int cn=0; static constexpr float CS=6;
  std::vector<float> hm; int hn=0;               // 1 m heightmap
  std::vector<CoverPt> covers; std::vector<Post> posts; std::vector<V3> patrol; std::vector<V3> crates,barrels,interior,mgs; std::vector<float> mgYaw; std::vector<V3> spawnPts; struct Rack{V3 p;float yaw;int gun;bool lying=false;}; struct Stain{V3 p,n;float w,h,rot;int kind;float a;}; std::vector<Stain> stains; struct Blaze{V3 p;float size;}; std::vector<Blaze> blazes; struct Crater{float x,z,r,d;bool fresh;}; std::vector<Crater> craters; std::vector<int> mgKind; std::vector<V3> mount; // kind: 0 M60, 1 M40 recoilless, 2 Super Bazooka on a jeep; mount: where that weapon pivots
  V3 plane,rrMount; bool hasPlane=false;  std::vector<Rack> racks; // rifles left lying about
  struct Field{float x0,z0,x1,z1;int type;}; std::vector<Field> fields; std::vector<TreeI> trees; V3 flag, antenna; std::vector<V3> lamps;
  std::vector<Stamp> stamps; std::vector<Vtx> v; std::vector<u32> i; std::vector<Chunk> chunks; std::vector<Box> occ; std::vector<Vtx> tv; std::vector<u32> ti; std::vector<Chunk> tchunks;
  void build(int map,bool graphics,int leafy=2); // 0 Kestrel, 1 Kestrel small, 2 Grass Steel, 3-5 the Saigon campaign, 6-8 the War of the Flags: Kestrel, the Bird Dog's clearing, the palm road
  float height(float x,float z)const; V3 normalAt(float x,float z)const; void splat(float x,float z,float out[4])const; u8 ground(float x,float z)const;
  Hit ray(V3 o,V3 d,float tmax,bool bullets=true)const; bool los(V3 a,V3 b)const;
  void query(V3 mn,V3 mx,std::vector<int>&out)const;
  void move(V3&p,V3&vel,float r,float h,float dt,bool&ground,float step)const;
  bool inBase(V3 p,float m=0)const{return fabsf(p.x)<hx+m&&fabsf(p.z)<hz+m;}
  float roadDist(float x,float z)const;
  // navigation
  int nn=0; std::vector<u8> nav; bool walk(int x,int z)const{return x>=0&&z>=0&&x<nn&&z<nn&&nav[z*nn+x];} bool walkP(V3 p)const{return walk((int)floorf(p.x+half),(int)floorf(p.z+half));}
  bool navLine(V3 a,V3 b)const; bool path(V3 a,V3 b,std::vector<V3>&out); V3 nearestWalk(V3 p)const; int tn=0; std::vector<u8> tnav; bool tankFree(V3 p)const{int x=(int)floorf((p.x+half)*.5f),z=(int)floorf((p.z+half)*.5f);return x>=2&&z>=2&&x<tn-2&&z<tn-2&&tnav[z*tn+x];} void tankPath(V3 a,V3 b,std::vector<V3>&out)const;
 void dropMesh(){ std::vector<Vtx>().swap(v);std::vector<u32>().swap(i);std::vector<Vtx>().swap(tv);std::vector<u32>().swap(ti); std::vector<Stamp>().swap(stamps); } // the GPU has its own copy; the game only needs boxes, heights and paths
 private:
  std::vector<float> gc; std::vector<int> from,stamp; int stampN=0; mutable std::vector<int> qstamp; 
  void bakeAO(); void finish(Mesh&solid,Mesh&cut,Mesh&detail);
};

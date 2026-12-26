#pragma once
#include "render.h"
#include "sim.h"
#include "pose.h"
#include "audio.h"
struct Fx{
  struct Meta{float size,grow,life,max,a,rot,spin,layer,add;V3 c;float stretch;}; std::vector<float> pos,vel; std::vector<Meta> meta; std::vector<Decal> decals; size_t dec=0; struct Tr{V3 a,b;float t,L;bool us;}; std::vector<Tr> tr; struct Fl{V3 p,c;float r,t,m;}; std::vector<Fl> fl; Ragdoll rag[MAXS]; int ragGen[MAXS]={}; u8 ragTeam[MAXS]={}; int ragKind[MAXS]={}; float shake=0,hurt=0,flash=0,hitT=0,killT=0; bool hitHead=false; struct Dmg{V3 p;float t;}; std::vector<Dmg> dmg; Rng r{5}; float lastStep[MAXS]={}; V3 muzzle; int shotN=0; float amb[MAXS]={}; int ambK=0,ambNext=0; float heartT=0; std::vector<Fl> fires; float engT[MAXT]={}; int hide=0; float hueyT[2]={}; void man(Scene&sc,const World*w,V3 p,float yaw,int look,int gun,const PoseIn&in,V3 tint={1,1,1},float amb=1,float size=1); void vehicle(Scene&sc,int kind,const M4&m,float spin=0); static bool heli(const World&w,float t,V3&p,float&yaw,float&pit); M4 tankMat(const Sim&s,int k)const; float crackle=0;
  void clear(); void add(V3 p,V3 v,float size,float grow,float life,float a,V3 c,int layer,float add=0,float g=0,float stretch=0); void event(const Ev&e,Sim&s,Audio&au,V3 eye); void step(Sim&s,Audio&au,float dt,V3 eye,int quality); void scene(Scene&sc,Sim&s,int skip,float dt); struct Lamp{V3 p,c;float r,w;bool on;}; std::vector<Lamp> lamp; void lamps(Scene&sc,Sim&s,float dt); void impact(V3 p,V3 n,int mat,Audio&au,V3 eye); void decal(V3 p,V3 n,float s,int layer);
};

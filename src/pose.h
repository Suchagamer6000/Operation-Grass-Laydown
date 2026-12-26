#pragma once
#include "world.h"
struct PoseIn{ V3 pos; float yaw=0,pitch=0,stance=0,speed=0,moveYaw=0,phase=0,aim=1,sprint=0,reload=0,kick=0,time=0,wound=0; float who=0; /* 0..1: no two men stand, carry or look about alike */ int arms=0; /* 1 empty-handed and running, 2 at a steering wheel, 3 waving everyone on, 4 hands on head, 5 carrying a bundle */ };
struct Pose{ V3 j[J_COUNT]; V3 eL,eR,kL,kR,rp,rc,hd; M4 gun; };
void poseSoldier(const PoseIn&,const World*w,Pose&out);
void poseBones(const Pose&,M4*bones);
struct Ragdoll{ V3 p[J_COUNT],q[J_COUNT]; V3 hd; float t=0; M4 gun; V3 gv; float gy=0; bool on=false; void start(const Pose&,V3 vel,V3 hit,V3 imp,bool head); void step(const World&,float dt); void toPose(Pose&)const; };

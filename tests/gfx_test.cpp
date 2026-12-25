// Culling must be invisible, and memory must stay inside its budget. Needs a display; exits 77 (skipped) without one.
// gfx_test [first map] [last map] [views]
#include "../src/render.h"
#include "../src/pose.h"
#include "../src/sim.h"
#include <cstdio>
Atmos atmosphere(float,int,float,float);
int main(int c,char**v){ SDL_setenv("GRASS_BC","1",1); /* test what real cards run */ int m0=c>1?atoi(v[1]):0,m1=c>2?atoi(v[2]):5,N=c>3?atoi(v[3]):8,bad=0; tuneHeap(); if(SDL_Init(SDL_INIT_VIDEO)<0){puts("no display: skipped");return 77;} SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,3);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,3);SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE); const int W=640,H=360; SDL_Window*win=SDL_CreateWindow("gfx test",0,0,W,H,SDL_WINDOW_OPENGL); if(!win||!SDL_GL_CreateContext(win)){puts("no OpenGL 3.3: skipped");return 77;}
  Renderer r; if(!r.init())return 77; Settings s; s.applyPreset(3); s.texSize=64; s.ssao=s.shafts=s.dof=s.grain=s.bloom=s.fxaa=false; s.shadowRes=1024; std::vector<unsigned char> A(W*H*4),B(W*H*4); World w; bool first=true;
  for(int map=m0;map<=m1;map++){ w=World(); w.build(map,true); if(first){r.applySettings(s,W,H);first=false;} r.loadWorld(w); w.dropMesh(); Rng q(40+map); long diff=0,worst=0; long on=0,off=0; int cast=0,cut=0,occ=0;
    for(int k=0;k<N;k++){ Scene sc; float X,Z; do{X=q.r(-1,1)*(w.hx+20);Z=q.r(-1,1)*(w.hz+20);}while(!w.walkP({X,0,Z})); sc.eye={X,w.height(X,Z)+(k%3?1.65f:.5f),Z}; sc.yaw=q.r(-3.1f,3.1f);sc.pitch=q.r(-.25f,.2f);sc.roll=0;sc.fov=k%4==3?22:58;sc.time=1; const float tod[4]={.2f,1.f,1.8f,2.3f}; sc.at=atmosphere(tod[k%4],0,1,1);
      for(int e=0;e<26;e++){ V3 p(X+q.r(-45,45),0,Z+q.r(-45,45)); if(e<5)p=V3(X+q.r(-7,7),0,Z+q.r(-7,7)); p.y=w.height(p.x,p.z); PoseIn in; in.pos=p;in.yaw=q.r(-3,3);in.stance=q.f();in.aim=1; Pose o; poseSoldier(in,nullptr,o); SoldierDraw d; poseBones(o,d.bones); d.head=e%NHEAD;d.gear=e%MODELS;d.pos=p;d.tint={1,1,1};d.gun=o.gun;d.gunKind=e%4;d.amb=1; sc.sol.push_back(d); }
      for(int e=0;e<8;e++){ V3 p(X+q.r(-60,60),0,Z+q.r(-60,60)); p.y=w.height(p.x,p.z); M4 t=translate(p)*rotY(q.r(-3,3)); if(w.tanks||w.cam){for(int z=0;z<3;z++)sc.props.push_back({10+(e%3)*3+z,t*translate({0,z?1.4f:0,0})}); sc.props.push_back({40+e%3,t*translate({0,e%3==2?14.f:0,6})});} else sc.props.push_back({e%4,t}); }
      for(int e=0;e<40;e++)sc.spr.push_back({V3(X+q.r(-50,50),q.r(0,6),Z+q.r(-50,50)),q.r(.2f,2.5f),{.6f,.6f,.6f},.6f,q.r(0,6),0,e%5?V3():V3(q.r(-6,6),.5f,3),0});
      for(int m=0;m<2;m++){ Scene z=sc; s.occlusion=m; r.applySettings(s,W,H); r.render(z); glBindFramebuffer(GL_READ_FRAMEBUFFER,0); glReadPixels(0,0,W,H,GL_RGBA,GL_UNSIGNED_BYTE,(m?B:A).data()); if(m){on+=r.stats.tris;cast+=r.stats.casters;cut+=r.stats.castersCut;occ+=r.stats.occluded;}else off+=r.stats.tris; }
      long d=0; for(int i=0;i<W*H*4;i++)if(i%4!=3&&abs((int)A[i]-B[i])>8)d++; diff+=d;worst=std::max(worst,d); if(d>60)printf("  map %d view %d at %.1f,%.1f,%.1f yaw %.2f pitch %.2f fov %.0f: %ld samples differ\n",map,k,X,sc.eye.y,Z,sc.yaw,sc.pitch,sc.fov,d); }
    bool ok=worst<=60; bad+=!ok; printf("map %d: %d views, %ld of %ld samples differ, %d things hidden, %d of %d shadow casters skipped, triangles %ldk -> %ldk  %s\n",map,N,diff,(long)N*W*H*3,occ,cut,cast,off/1000,on/1000,ok?"ok":"FAILED"); fflush(stdout); }
  // what the game itself holds on the graphics card, at 1280x720 with the biggest map
  { w=World(); w.build(0,true); for(int p=2;p<4;p++){ Settings t; t.applyPreset(p); r.applySettings(t,1280,720); r.loadWorld(w); if(!canBC()){puts("no texture compression here: budget not checked");break;} float mb=gpuTotal()/1048576.f,lim=p==2?130.f:190.f; bool ok=mb<lim&&glGetError()==0; bad+=!ok; printf("%s: %.0f MB of graphics data, budget %.0f  %s\n",PRESETS[p],mb,lim,ok?"ok":"FAILED"); } }
  puts(bad?"GRAPHICS TEST FAILED":"GRAPHICS TEST PASSED"); return bad?1:0; }

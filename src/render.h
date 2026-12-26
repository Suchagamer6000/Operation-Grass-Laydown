#pragma once
#include "gl.h"
#include "world.h"
#include "settings.h"
#include "people.h"
#include "looks.h"
#include <string>
#include <map>
#include <functional>
void buildTextures(int size,int bump,GLuint&alb,GLuint&nrm,int aniso); void bumpSwizzle(); void buildSprites(GLuint&); void buildClouds(GLuint&);
extern int shaderErrors;
struct Shader{ GLuint id=0; std::map<std::string,GLint> loc; bool make(const char*name,const std::string&defs,const char*vs,const char*fs); void use(){glUseProgram(id);} GLint u(const char*n){auto i=loc.find(n);if(i!=loc.end())return i->second;return loc[n]=glGetUniformLocation(id,n);}
  void i1(const char*n,int v){glUniform1i(u(n),v);} void f1(const char*n,float v){glUniform1f(u(n),v);} void v3(const char*n,V3 v){glUniform3f(u(n),v.x,v.y,v.z);} void v4(const char*n,V3 v,float w){glUniform4f(u(n),v.x,v.y,v.z,w);} void m4(const char*n,const M4&m){glUniformMatrix4fv(u(n),1,0,m.m);} };
struct GpuMesh{ GLuint vao=0,vb=0,ib=0; u32 n=0; GLenum it=GL_UNSIGNED_INT; size_t bytes=0; V3 mn,mx; void upload(const std::vector<Vtx>&v,const std::vector<u32>&i,bool skin=false); void draw()const{if(n){glBindVertexArray(vao);glDrawElements(GL_TRIANGLES,(GLsizei)n,it,0);}} void drop(); }; // skin=false: 32-byte vertices without bones
struct Span{ u32 off=0,n=0; int base=0; }; struct RChunk{ V3 mn{1e9f,1e9f,1e9f},mx{-1e9f,-1e9f,-1e9f}; Span s[7]; }; // solid, cut-out, small clutter, solid at two distances, solid for two kinds of shadow map; 16-bit indices from base
struct Light{ V3 p; V3 c; float r; };
struct Sprite{ V3 p; float size; V3 c; float a; float rot; float layer; V3 dir; float add; }; // dir != 0 stretches along it; add=1 additive
struct Decal{ V3 p,n; float s,rot; float layer; float fade; float s2=0; };
struct Atmos{ V3 sunDir,sun,sky,ground,fog,fogSun,zenith; float density,cloud,exposure,night;  V3 tone{1.04f,1.0f,.85f}; };
struct GpuLod{ GpuMesh m; u32 off[3]={},cnt[3]={},body[3]={}; /* body: how many of cnt are not on the head */ void upload(const LodMesh&l); };
struct SoldierDraw{ M4 bones[B_COUNT]; int head=0,gear=0; float scale=1; V3 pos; V3 tint; M4 gun; int gunKind; float amb; bool shadowOnly=false; int fac=-1; float dye=1; u8 hat=HAT_OWN,hair=H_NONE,face=F_NONE,bits=0,hc=0; float stub=-1; V3 skin{1,1,1}; void wear(const Look&l){head=l.head;gear=l.gear;hat=l.hat;hair=l.hair;face=l.face;bits=l.bits;hc=l.hc;stub=l.stub;skin=l.skin;} };  // gunKind -1 none, else a weapon id
struct PropDraw{ int kind; M4 m; V3 tint{1,1,1}; }; // 5 M40, 6 jeep bazooka, 7 rocket, 10+3*type+part armour;
//  // 0 grenade 1 tripod 2 M60 3 barrel 4 magazine, 100+ weapon lying about
struct ViewModel{ int kind=-1; M4 gun; M4 mag; bool showMag=true; M4 armL,armR; bool arms=true; float amb=1; int hands=0; };
struct Scene{ V3 eye; float yaw,pitch,roll; float fov; float time; Atmos at; std::vector<SoldierDraw> sol; std::vector<PropDraw> props; std::vector<Sprite> spr; const std::vector<Decal>*decals=nullptr; std::vector<Light> lights; ViewModel vm; float ads=0,hurt=0,lowhp=0,flash=0,down=0; };
struct Stats{ int chunks=0,chunksDrawn=0,occluded=0,casters=0,castersCut=0,tris=0,soldiers=0,soldiersDrawn=0,draws=0; float cpuMs=0; };
// 256x128 software depth buffer: the CPU rasterises walls, then asks "could any pixel of this box be seen?"
struct Occlusion{ static const int W=256,H=128; float z[W*H+8]; M4 vp; V3 eye; void begin(const M4&vp,V3 eye); void addBox(const Box&b); bool visible(V3 mn,V3 mx)const; bool sweep(V3 mn,V3 mx,V3 dir,float dist,V3 fwd,float d0,float d1)const; private: void poly(V3*,int); };
struct Renderer{
  Settings st; int W=0,H=0,rw=0,rh=0; Stats stats; const World*w=nullptr; Occlusion occ; M4 view,proj,vp; float farD=200,vfov=60;
  bool init(); void applySettings(const Settings&,int W,int H); void loadWorld(const World&w); void unloadWorld(); size_t modelBytes()const; void render(Scene&s); 
  // 2D overlay
  void uiBegin(); void uiEnd(); void rect(float x,float y,float w,float h,V3 c,float a); void grad(float x,float y,float w,float h,V3 c,float a0,float a1,bool horiz); void quadRot(float cx,float cy,float w,float h,float rot,V3 c,float a); float text(float x,float y,float size,const std::string&s,V3 c,float a=1,int align=0,int font=0,bool shadow=true); float textW(float size,const std::string&s,int font=0);
  void shot(const std::string&bmp);
 private:
  Shader sFar,sInst,sDepthInst,sCrowd,sDepthCrowd; struct ManI{ V3 tint; float dye; V3 face; float amb,row,hat; }; struct Batch{ GLuint vao; GLenum it; u32 n; size_t off; float tri,slot; std::vector<ManI> men; }; std::vector<Batch> bat; std::map<std::pair<GLuint,size_t>,int> batAt; GLuint boneT=0,manVb=0; std::vector<int> manRow,bandRow; void bones(const Scene&sc); void crowd(Shader&s,Scene&sc,int cas); struct StampCell{ V3 mn{1e9f,1e9f,1e9f},mx{-1e9f,-1e9f,-1e9f}; u32 a=0,n=0; }; std::vector<StampGPU> stI; std::vector<u8> stK; std::vector<StampCell> stC; StampLod stL[P_COUNT]; GLuint stVao=0,stVb=0,stIb=0,stIn=0,stA=0,stN=0; std::vector<StampGPU> stLoose; std::vector<std::vector<StampGPU>> stBin; void loadStamps(); void dropStamps(); void drawStamps(Shader&s,const Scene&sc,int cas);
  Shader sWorld,sCut,sTerr,sSkin,sGrass,sSky,sDepth,sDepthCut,sDepthSkin,sSprite,sDecal,sDown,sUp,sBlur,sAo,sShaft,sPost,sFxaa,sUi;
  GLuint alb=0,nrm=0,sprites=0,clouds=0,font=0; GpuMesh gStat,gTerr,gGun[9][2],gSB,gRkt,gTank[9][2],gVeh[10],gMag,gMag14,gRR,gNade,gTri,gBarrel,gBlade,gBox; GpuLod gBody[NFAC],gHead[NHEAD],gGear[MODELS],gHair[NHEAD][H_COUNT],gFace[NHEAD][F_COUNT],gBit[NBITS]; GpuMesh gArmR[5],gArmL[5]; GLuint chA=0,chN=0; int curChar=0; void people(int size); GLuint quadVao=0; GLuint grassVb=0; struct GCell{u32 off,n;V3 mn,mx;u8 kind;}; std::vector<RChunk> rc,tc; std::vector<int> order,torder; float lowest=0; int grassAt=-1; bool heavy=false; void buildGrass(); void models(bool armour); bool boxSeen(V3 mn,V3 mx)const; float planes_[24]; bool shadowSeen(V3 mn,V3 mx,V3 sun,V3 eye,V3 fwd,int cas); std::vector<GCell> gcells; GLuint grassVao=0;
  GLuint flagVao=0; GpuMesh gFlag; GLuint sprVao=0,sprVb=0,decVao=0,decVb=0,uiVao=0,uiVb=0;
  GLuint softT=0; int softW=0,softH=0; GLuint fbo=0,colT=0,depT=0,msFbo=0,msC=0,msD=0,depCopyFbo=0,depCopy=0,shFbo=0,shT=0,bFbo=0,bT[6]={},bw[6]={},bh[6]={},aoFbo=0,aoT[2]={},ldrFbo=0,ldrT=0,shaftT=0,shaftFbo=0; int curTex=0; bool curNM=false; int curShadow=-1; int curMsaa=-1;
  std::vector<float> soa[6]; std::vector<u8> vis,dvis; std::vector<u8> tvis,cvis; struct UV{float x,y,u,v;u8 c[4];float m;}; std::vector<UV> ui;
  void targets(); void shaders(); void common(Shader&s,const Scene&sc); void cull(const M4&vp,const std::vector<RChunk>&c,std::vector<u8>&out,float maxd,V3 eye); void shadows(Scene&s); void drawChunks(const std::vector<RChunk>&c,const std::vector<u8>&v,int part,const std::vector<int>*order=nullptr,const std::vector<u8>*sel=nullptr); std::vector<u8> lodSel; void fsq(); M4 shM[3]; float shSplit[3]; void skinned(Shader&s,Scene&sc,int cas,const M4*vp); std::vector<u8> solVis;
};

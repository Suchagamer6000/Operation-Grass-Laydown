// Shared pieces of the 3DS asset baker: detail sampling, shrink-wrapping, simplifying, unwrapping, ray casting. Runs on a PC, never on the console.
#pragma once
#include <GL/gl.h>
#include "pc/people.h"
#include "pc/pose.h"
#include "pc/world.h"
#include "../source/format.h"
#include <vector>
#include <map>
#include <thread>
#include <atomic>
#include <string>
#include <functional>
#include <cstring>
#include <cstdio>
#include <unordered_map>
typedef std::vector<u32> Idx; typedef uint64_t u64;
struct Img{ int w=0,h=0; std::vector<float> p; Img(){} Img(int W,int H):w(W),h(H),p((size_t)W*H*4,0){} float*at(int x,int y){return &p[((size_t)y*w+x)*4];} };
void savePNG(const std::string&f,const Img&i,bool alpha);
V3 matColor(int layer,float u,float v,float&alpha); // colour of a PC material, 0..1 in display space
extern People PPL;
inline void parfor(int n,const std::function<void(int)>&f){ std::atomic<int> j{0}; std::vector<std::thread> t; for(int k=0;k<3;k++)t.emplace_back([&]{for(;;){int q=j++;if(q>=n)break;f(q);}}); for(auto&x:t)x.join(); }
// A soup of full-detail PC triangles that can be asked "what is nearest here, and what does it look like?"
struct Hi{ std::vector<Vtx> v; Idx i; float cs=.03f; std::unordered_map<u64,std::vector<u32>> g; V3 mn{1e9f,1e9f,1e9f},mx{-1e9f,-1e9f,-1e9f};
  void add(const std::vector<Vtx>&V,const Idx&I,const M4&m=ident(),int forceBone=-1); void build(float cell);
  static u64 key(int x,int y,int z){return ((u64)(x+4096)<<40)|((u64)(y+4096)<<20)|(u64)(z+4096);}
  bool nearest(V3 p,V3 n,float maxd,u32&tri,V3&bc,float&d)const; V3 color(u32 tri,V3 bc,float&a)const; V3 normal(u32 tri,V3 bc)const; };
extern thread_local float gHit[4]; /* what was under the brush: layer, edge, openness */
struct Lo{ std::vector<V3> p,n; std::vector<float> u,v; std::vector<u8> b0,b1; std::vector<float> w; Idx i; };
Lo shrinkWrap(const Hi&h,float voxel,float fat,int tris,float close=0);     // closed skin around any triangle soup, simplified
Lo decimate(const Hi&h,int tris,float err=.5f);                // keep the original surfaces
void weld(Lo&m,float eps); void normals(Lo&m,float creaseCos);
Idx lod(const Lo&m,int tris);
void cacheOrder(u32*I,size_t n,size_t nv); // same triangles, in the order that lets the chip reuse the corners it has just worked out
void unwrap(std::vector<Lo*> m,int size,int pad);              // one shared atlas, uv 0..1, v down
void project(const std::vector<Lo*>&m,const std::vector<const Hi*>&h,Img&out,float maxd,const std::function<V3(V3 c,V3 p,V3 n)>&grade);
void skin(Lo&m,const Hi&h);
// ray casting against a triangle soup
struct Rays{ std::vector<V3> a,e1,e2; struct N{V3 mn,mx;int l,r,s,n;}; std::vector<N> t; std::vector<int> id; void add(V3 p,V3 q,V3 r){a.push_back(p);e1.push_back(q-p);e2.push_back(r-p);} void build(); bool hit(V3 o,V3 d,float tmax)const; };
// painter: orthographic picture of a soup (icons, tree cards, the sandbag tile)
Img picture(const Hi&h,V3 right,V3 up,V3 centre,float halfW,float halfH,int W,int H,V3 sun,float amb,bool cut);

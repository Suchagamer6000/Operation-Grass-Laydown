#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>
#include "kasm.h"
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32;
constexpr float PI=3.14159265f;
struct V3{ float x=0,y=0,z=0; V3(){} V3(float a,float b,float c):x(a),y(b),z(c){}
  V3 operator+(V3 b)const{return{x+b.x,y+b.y,z+b.z};} V3 operator-(V3 b)const{return{x-b.x,y-b.y,z-b.z};}
  V3 operator*(float s)const{return{x*s,y*s,z*s};} V3 operator*(V3 b)const{return{x*b.x,y*b.y,z*b.z};} V3 operator-()const{return{-x,-y,-z};}
  void operator+=(V3 b){x+=b.x;y+=b.y;z+=b.z;} void operator-=(V3 b){x-=b.x;y-=b.y;z-=b.z;} void operator*=(float s){x*=s;y*=s;z*=s;}
  float& operator[](int i){return (&x)[i];} float operator[](int i)const{return (&x)[i];} };
inline float dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V3 cross(V3 a,V3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V3 a){return sqrtf(dot(a,a));}
inline V3 norm(V3 a){float l=len(a);return l>1e-8f?a*(1/l):V3(0,1,0);}
inline float lerp(float a,float b,float t){return a+(b-a)*t;}
inline V3 lerp(V3 a,V3 b,float t){return a+(b-a)*t;}
inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;}
inline float sstep(float a,float b,float x){x=clampf((x-a)/(b-a),0,1);return x*x*(3-2*x);}
inline float approach(float a,float b,float rate,float dt){return a+(b-a)*(1-expf(-rate*dt));}
inline V3 approach(V3 a,V3 b,float rate,float dt){return a+(b-a)*(1-expf(-rate*dt));}
inline float wrapPi(float a){while(a>PI)a-=2*PI;while(a<-PI)a+=2*PI;return a;}
inline V3 flat(V3 v){v.y=0;return v;}
// yaw 0 looks north (-Z), +90 degrees looks east (+X)
inline V3 dirOf(float yaw,float pitch){float c=cosf(pitch);return{sinf(yaw)*c,sinf(pitch),-cosf(yaw)*c};}
inline V3 rightOf(float yaw){return{cosf(yaw),0,sinf(yaw)};}
inline float yawOf(V3 d){return atan2f(d.x,-d.z);}
struct M4{ float m[16]; };
inline M4 ident(){return{{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};}
inline M4 operator*(const M4&a,const M4&b){M4 r;k_mat4_mul(r.m,a.m,b.m);return r;}
inline M4 translate(V3 t){M4 r=ident();r.m[12]=t.x;r.m[13]=t.y;r.m[14]=t.z;return r;}
inline M4 scaleM(float x,float y,float z){M4 r=ident();r.m[0]=x;r.m[5]=y;r.m[10]=z;return r;}
inline M4 basis(V3 x,V3 y,V3 z,V3 t){return{{x.x,x.y,x.z,0,y.x,y.y,y.z,0,z.x,z.y,z.z,0,t.x,t.y,t.z,1}};}
inline M4 rotX(float a){float c=cosf(a),s=sinf(a);return basis({1,0,0},{0,c,s},{0,-s,c},{});}
inline M4 rotY(float a){float c=cosf(a),s=sinf(a);return basis({c,0,-s},{0,1,0},{s,0,c},{});}
inline M4 rotZ(float a){float c=cosf(a),s=sinf(a);return basis({c,s,0},{-s,c,0},{0,0,1},{});}
// model matrix for something facing (yaw,pitch) in the convention above
inline M4 orient(float yaw,float pitch,V3 t){return translate(t)*rotY(-yaw)*rotX(pitch);}
inline V3 xfp(const M4&m,V3 p){const float*a=m.m;return{a[0]*p.x+a[4]*p.y+a[8]*p.z+a[12],a[1]*p.x+a[5]*p.y+a[9]*p.z+a[13],a[2]*p.x+a[6]*p.y+a[10]*p.z+a[14]};}
inline V3 xfd(const M4&m,V3 p){const float*a=m.m;return{a[0]*p.x+a[4]*p.y+a[8]*p.z,a[1]*p.x+a[5]*p.y+a[9]*p.z,a[2]*p.x+a[6]*p.y+a[10]*p.z};}
inline M4 rigidInv(const M4&m){const float*a=m.m;M4 r={{a[0],a[4],a[8],0,a[1],a[5],a[9],0,a[2],a[6],a[10],0,0,0,0,1}};V3 t=xfd(r,{a[12],a[13],a[14]});r.m[12]=-t.x;r.m[13]=-t.y;r.m[14]=-t.z;return r;}
inline M4 perspective(float fovy,float asp,float n,float f){float t=1/tanf(fovy/2);M4 r={{t/asp,0,0,0,0,t,0,0,0,0,(f+n)/(n-f),-1,0,0,2*f*n/(n-f),0}};return r;}
inline M4 ortho(float l,float r,float b,float t,float n,float f){return{{2/(r-l),0,0,0,0,2/(t-b),0,0,0,0,-2/(f-n),0,-(r+l)/(r-l),-(t+b)/(t-b),-(f+n)/(f-n),1}};}
inline M4 lookDir(V3 eye,V3 f,V3 up){V3 z=-f,x=norm(cross(up,z)),y=cross(z,x);return rigidInv(basis(x,y,z,eye));}
// small deterministic RNG so every machine on the LAN builds the same map
struct Rng{u32 s;Rng(u32 a=1):s(a*2654435761u+1){} u32 u(){s^=s<<13;s^=s>>17;s^=s<<5;return s;} float f(){return (u()>>8)*(1.f/16777216.f);} float r(float a,float b){return a+(b-a)*f();} int i(int n){return (int)(u()%(u32)n);} };
inline u32 ihash(int x,int y,int s){u32 h=(u32)x*374761393u+(u32)y*668265263u+(u32)s*2246822519u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
inline float hashf(int x,int y,int s){return (ihash(x,y,s)>>8)*(1.f/16777216.f);}
// value noise, optionally tileable with period per
inline float vnoise(float x,float y,int s,int per=0){int xi=(int)floorf(x),yi=(int)floorf(y);float fx=x-xi,fy=y-yi;fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);
  auto w=[&](int a){return per?((a%per)+per)%per:a;};int x0=w(xi),x1=w(xi+1),y0=w(yi),y1=w(yi+1);
  return lerp(lerp(hashf(x0,y0,s),hashf(x1,y0,s),fx),lerp(hashf(x0,y1,s),hashf(x1,y1,s),fx),fy);}
inline float fbm(float x,float y,int s,int oct,int per=0){float a=.5f,r=0,n=0;for(int i=0;i<oct;i++){r+=a*vnoise(x,y,s+i*17,per);n+=a;a*=.5f;x*=2;y*=2;per*=2;}return r/n;}

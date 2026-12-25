#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int8_t s8; typedef int16_t s16; typedef int32_t s32; typedef int64_t s64;
constexpr float PI_=3.14159265f;
struct V3{ float x,y,z; V3():x(0),y(0),z(0){} V3(float a,float b,float c):x(a),y(b),z(c){} V3 operator+(const V3&b)const{return{x+b.x,y+b.y,z+b.z};} V3 operator-(const V3&b)const{return{x-b.x,y-b.y,z-b.z};} V3 operator*(float s)const{return{x*s,y*s,z*s};} V3 operator-()const{return{-x,-y,-z};} void operator+=(const V3&b){x+=b.x;y+=b.y;z+=b.z;} void operator*=(float s){x*=s;y*=s;z*=s;} };
inline float dot(const V3&a,const V3&b){return a.x*b.x+a.y*b.y+a.z*b.z;} inline V3 cross(const V3&a,const V3&b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len2(const V3&a){return dot(a,a);} inline float len(const V3&a){return sqrtf(len2(a));} inline V3 norm(const V3&a){float l=len(a);return l>1e-6f?a*(1/l):V3(0,1,0);}
inline float clampf(float x,float a,float b){return x<a?a:x>b?b:x;} inline float lerp(float a,float b,float t){return a+(b-a)*t;} inline V3 lerp(const V3&a,const V3&b,float t){return a+(b-a)*t;} inline float sstep(float a,float b,float x){x=clampf((x-a)/(b-a),0,1);return x*x*(3-2*x);}
inline float wrapPi(float a){while(a>PI_)a-=2*PI_;while(a<-PI_)a+=2*PI_;return a;} inline float approach(float a,float b,float k){return a+(b-a)*(k>1?1:k);} inline float mn(float a,float b){return a<b?a:b;} inline float mx(float a,float b){return a>b?a:b;}
// yaw 0 looks north (-Z), +90 degrees looks east (+X), as on the PC
inline V3 dirOf(float y,float p){float c=cosf(p);return{sinf(y)*c,sinf(p),-cosf(y)*c};} inline V3 rightOf(float y){return{cosf(y),0,sinf(y)};} inline float yawOf(const V3&d){return atan2f(d.x,-d.z);}
struct Rng{u32 s;Rng(u32 a=1):s(a*2654435761u+1){if(!s)s=1;} u32 u(){s^=s<<13;s^=s>>17;s^=s<<5;return s;} float f(){return (u()>>8)*(1.f/16777216.f);} float r(float a,float b){return a+(b-a)*f();} int i(int n){return (int)(u()%(u32)n);} };

// Plain C++ twins of kestrel.asm: the fallback on non-x86 machines and the yardstick for the tests.
#include "kasm.h"
#include <cmath>
#include <cstring>
#include <algorithm>
extern "C" {
void ref_mat4_mul(float* o,const float* a,const float* b){ float r[16];
  for(int c=0;c<4;c++)for(int i=0;i<4;i++)r[c*4+i]=(a[i]*b[c*4]+a[4+i]*b[c*4+1])+(a[8+i]*b[c*4+2]+a[12+i]*b[c*4+3]);
  memcpy(o,r,64);}
void ref_cull_boxes(const float* const* s,const float* p,uint8_t* v,uint32_t n){
  for(uint32_t i=0;i<n;i++){ v[i]=1; for(int k=0;k<6;k++){const float*q=p+k*4;
    float d=q[3]+q[0]*s[0][i]+q[1]*s[1][i]+q[2]*s[2][i]+fabsf(q[0])*s[3][i]+fabsf(q[1])*s[4][i]+fabsf(q[2])*s[5][i]; if(!(d>=0)){v[i]=0;break;} } } }
void ref_occ_span(float* r,const float* z,uint32_t n){ for(uint32_t i=0;i<n;i++) r[i]=std::max(r[i],z[0]+z[1]*i); }
uint32_t ref_occ_test(const float* r,uint32_t n,const float* z){ for(uint32_t i=0;i<n;i++) if(r[i]<*z) return 1; return 0; }
void ref_ray_boxes(const float* b,const float* r,uint32_t n,float* t){
  for(uint32_t g=0;g<n;g++,b+=24,t+=4)for(int i=0;i<4;i++){ float a=0,e=r[6];
    for(int k=0;k<3;k++){ float x=(b[k*4+i]-r[k])*r[3+k],y=(b[12+k*4+i]-r[k])*r[3+k]; a=std::max(a,std::min(x,y)); e=std::min(e,std::max(x,y)); }
    t[i]=a<=e?a:1e30f; } }
void ref_mix(float* d,const float* s,uint32_t n,const float* g){ for(uint32_t i=0;i<n;i++){d[2*i]+=s[i]*g[0];d[2*i+1]+=s[i]*g[1];} }
void ref_to_s16(int16_t* d,const float* s,uint32_t n){ for(uint32_t i=0;i<(n&~7u);i++) d[i]=(int16_t)lrintf(std::min(32767.f,std::max(-32768.f,s[i]*32767.f))); }
void ref_particles(float* p,float* v,uint32_t n,const float* q){ for(uint32_t i=0;i<n;i++,p+=4,v+=4){
  v[0]*=q[1]; v[1]=v[1]*q[1]-v[3]*q[0]; v[2]*=q[1]; for(int k=0;k<3;k++)p[k]+=v[k]*q[0]; } }
uint32_t ref_hash(const void* p,uint32_t n){ uint32_t h=0x811C9DC5; auto b=(const uint8_t*)p; while(n--){h^=*b++;h*=0x01000193;} return h; }
}

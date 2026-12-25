// Checks every assembly routine against its C++ twin with random data and prints the speed-up.
#include "../src/kmath.h"
#include <cstdio>
#include <vector>
#include <chrono>
#include <cstring>
static int fails=0; static void ok(const char*n,bool c){printf("  %-14s %s\n",n,c?"ok":"FAILED");if(!c)fails++;}
static bool near_(const float*a,const float*b,int n,float e=1e-3f){for(int i=0;i<n;i++)if(!(fabsf(a[i]-b[i])<=e*std::max(1.f,fabsf(b[i]))))return false;return true;}
template<class F>static double ms(F f){auto t=std::chrono::steady_clock::now();f();return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();}
int main(){ Rng r(7); const int N=4096; std::vector<float>A(N*24),B(N*24),C(N*24),D(N*24); auto fill=[&](std::vector<float>&v,float s){for(auto&x:v)x=r.r(-s,s);};
 bool g=true; for(int k=0;k<500;k++){fill(A,9);k_mat4_mul(&C[0],&A[0],&A[16]);ref_mat4_mul(&D[0],&A[0],&A[16]);g&=near_(&C[0],&D[0],16);float al[16];memcpy(al,&A[0],64);k_mat4_mul(al,al,&A[16]);g&=near_(al,&D[0],16);} ok("mat4_mul",g);
 {std::vector<float>s[6];const float*p[6];for(int i=0;i<6;i++){s[i].resize(N);for(auto&x:s[i])x=i<3?r.r(-50,50):r.r(.1f,4);p[i]=s[i].data();}float pl[24];for(int i=0;i<6;i++){V3 n=norm({r.r(-1,1),r.r(-1,1),r.r(-1,1)});pl[i*4]=n.x;pl[i*4+1]=n.y;pl[i*4+2]=n.z;pl[i*4+3]=25;}
  std::vector<u8>u(N),v(N);k_cull_boxes(p,pl,u.data(),N);ref_cull_boxes(p,pl,v.data(),N);int c=0;for(auto x:v)c+=x;ok("cull_boxes",u==v&&c>50&&c<N-50);
  double a=ms([&]{for(int i=0;i<500;i++)k_cull_boxes(p,pl,u.data(),N);}),b=ms([&]{for(int i=0;i<500;i++)ref_cull_boxes(p,pl,v.data(),N);});printf("      culling: asm %.2f ms, C++ %.2f ms\n",a,b);}
 g=true;for(u32 n=0;n<70;n++){fill(A,1);B=A;float z[2]={r.r(-1,1),r.r(-.05f,.05f)};k_occ_span(&A[1],z,n);ref_occ_span(&B[1],z,n);g&=near_(&A[0],&B[0],80);float q=r.r(-1.1f,-.8f);g&=k_occ_test(&A[1],n,&q)==ref_occ_test(&A[1],n,&q);} ok("occlusion",g);
 {for(int b=0;b<N/4;b++)for(int i=0;i<4;i++)for(int k=0;k<3;k++){float c=r.r(-20,20),h=r.r(.2f,3);A[b*24+k*4+i]=c-h;A[b*24+12+k*4+i]=c+h;}
  g=true;int hits=0;for(int t=0;t<40;t++){V3 d=norm({r.r(-1,1),r.r(-1,1),r.r(-1,1)});float q[7]={r.r(-9,9),r.r(-9,9),r.r(-9,9),1/d.x,1/d.y,1/d.z,60};k_ray_boxes(&A[0],q,N/4,&C[0]);ref_ray_boxes(&A[0],q,N/4,&D[0]);g&=near_(&C[0],&D[0],N);for(int i=0;i<N;i++)hits+=D[i]<1e29f;}ok("ray_boxes",g&&hits>100);
  float q[7]={0,0,0,1.3f,2.1f,1.7f,60};double a=ms([&]{for(int i=0;i<500;i++)k_ray_boxes(&A[0],q,N/4,&C[0]);}),b=ms([&]{for(int i=0;i<500;i++)ref_ray_boxes(&A[0],q,N/4,&D[0]);});printf("      rays: asm %.2f ms, C++ %.2f ms\n",a,b);}
 g=true;for(u32 n=0;n<40;n++){fill(A,1);fill(C,1);D=C;float q[2]={.3f,.8f};k_mix(&C[0],&A[0],n,q);ref_mix(&D[0],&A[0],n,q);g&=near_(&C[0],&D[0],96);} ok("mix",g);
 {fill(A,1.8f);A[0]=1e9f;A[1]=-1e9f;std::vector<int16_t>x(512),y(512);k_to_s16(x.data(),&A[0],512);ref_to_s16(y.data(),&A[0],512);ok("to_s16",x==y);}
 {fill(A,5);fill(B,5);C=A;D=B;float q[4]={.016f,.98f,0,0};k_particles(&A[0],&B[0],300,q);ref_particles(&C[0],&D[0],300,q);ok("particles",near_(&A[0],&C[0],1300)&&near_(&B[0],&D[0],1300));}
 ok("hash",k_hash("kestrel",7)==ref_hash("kestrel",7)&&k_hash("",0)==ref_hash("",0));
 puts(fails?"ASM TESTS FAILED":"all assembly routines match their C++ reference"); return fails; }

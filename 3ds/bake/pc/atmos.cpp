#include "render.h"
// Four moments of the last night before the ceasefire, blended as the waves go by: dawn mist, pale noon, burning dusk, flare-lit night.
Atmos atmosphere(float t,int fogMode,float fogMul,float time){ struct K{V3 d,sun,sky,gr,fog,fs,zen;float den,cl,ex,ni;}; static const K k[4]={
  {{.62f,.30f,-.72f},{3.7f,2.65f,1.65f},{.50f,.56f,.64f},{.23f,.20f,.165f},{.50f,.50f,.50f},{1.30f,.98f,.62f},{.20f,.29f,.43f},.0098f,.55f,.98f,0},
  {{.45f,.62f,.42f},{3.6f,3.25f,2.7f},{.62f,.70f,.80f},{.30f,.265f,.21f},{.62f,.66f,.70f},{.95f,.88f,.74f},{.22f,.36f,.58f},.0062f,.62f,.84f,0},
  {{-.80f,.20f,.48f},{4.3f,2.15f,.85f},{.40f,.42f,.54f},{.22f,.17f,.135f},{.52f,.41f,.34f},{1.85f,.92f,.38f},{.16f,.20f,.36f},.0085f,.66f,1.04f,.05f},
  {{-.42f,.55f,-.60f},{.42f,.54f,.80f},{.105f,.135f,.20f},{.045f,.05f,.06f},{.050f,.065f,.095f},{.085f,.10f,.14f},{.012f,.020f,.042f},.0100f,.45f,1.9f,1}};
  t=t-4*floorf(t/4); int a=(int)t,b=(a+1)%4; float f=t-a; auto m=[&](V3 x,V3 y){return lerp(x,y,f);}; const K&A=k[a],&B=k[b]; Atmos o; o.sunDir=norm(m(norm(A.d),norm(B.d))+V3(0,.03f,0)); float dip=(a==2||a==3)?1-.55f*sinf(f*PI):1; o.sun=m(A.sun,B.sun)*dip;o.sky=m(A.sky,B.sky);o.ground=m(A.gr,B.gr);o.fog=m(A.fog,B.fog);o.fogSun=m(A.fs,B.fs);o.zenith=m(A.zen,B.zen);o.density=lerp(A.den,B.den,f);o.cloud=lerp(A.cl,B.cl,f);o.exposure=lerp(A.ex,B.ex,f);o.night=lerp(A.ni,B.ni,f);
  float mul=fogMode==0?.35f:fogMode==2?2.4f:fogMode==3?fogMul:.75f+.55f*sinf(time*.011f)*sinf(time*.017f+1)+.25f*sinf(time*.043f); o.density*=std::max(.12f,mul); return o; }

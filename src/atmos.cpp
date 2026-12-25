#include "render.h"
// Four moments of the last night before the ceasefire, blended as the waves go by: dawn mist, pale noon, burning dusk, flare-lit night.
Atmos atmosphere(float t,int fogMode,float fogMul,float time){ struct K{V3 d,sun,sky,gr,fog,fs,zen;float den,cl,ex,ni;}; static const K k[4]={
  {{.62f,.34f,-.72f},{5.2f,3.75f,2.35f},{.52f,.63f,.82f},{.33f,.26f,.19f},{.47f,.53f,.60f},{1.45f,1.08f,.68f},{.13f,.25f,.47f},.0062f,.50f,.86f,0},
  {{.45f,.62f,.42f},{5.3f,4.65f,3.65f},{.56f,.70f,.92f},{.40f,.32f,.23f},{.58f,.67f,.77f},{1.05f,.98f,.84f},{.12f,.27f,.55f},.0040f,.52f,.74f,0},
  {{-.80f,.24f,.48f},{5.9f,3.05f,1.25f},{.44f,.50f,.68f},{.33f,.225f,.155f},{.50f,.42f,.40f},{2.05f,1.05f,.44f},{.11f,.18f,.40f},.0054f,.60f,.92f,.05f},
  {{-.42f,.55f,-.60f},{.42f,.54f,.80f},{.105f,.135f,.20f},{.045f,.05f,.06f},{.050f,.065f,.095f},{.085f,.10f,.14f},{.012f,.020f,.042f},.0070f,.45f,1.9f,1}};
  t=t-4*floorf(t/4); int a=(int)t,b=(a+1)%4; float f=t-a; auto m=[&](V3 x,V3 y){return lerp(x,y,f);}; const K&A=k[a],&B=k[b]; Atmos o; o.sunDir=norm(m(norm(A.d),norm(B.d))+V3(0,.03f,0)); float dip=(a==2||a==3)?1-.55f*sinf(f*PI):1; o.sun=m(A.sun,B.sun)*dip;o.sky=m(A.sky,B.sky);o.ground=m(A.gr,B.gr);o.fog=m(A.fog,B.fog);o.fogSun=m(A.fs,B.fs);o.zenith=m(A.zen,B.zen);o.density=lerp(A.den,B.den,f);o.cloud=lerp(A.cl,B.cl,f);o.exposure=lerp(A.ex,B.ex,f);o.night=lerp(A.ni,B.ni,f);
  float mul=fogMode==0?.35f:fogMode==2?2.4f:fogMode==3?fogMul:.75f+.55f*sinf(time*.011f)*sinf(time*.017f+1)+.25f*sinf(time*.043f); o.density*=std::max(.12f,mul); return o; }

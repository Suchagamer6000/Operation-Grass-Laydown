#pragma once
// GLSL. One lit "uber" shader is compiled in several flavours; quality settings become #defines so weak GPUs never pay for what is off.
static const char* VS_MAIN=R"(
layout(location=0) in vec3 aP; layout(location=1) in vec4 aN; layout(location=2) in vec4 aT; layout(location=3) in vec2 aUV; layout(location=4) in vec4 aC; layout(location=5) in vec4 aX; layout(location=6) in vec4 aW;
#ifdef GRASS
layout(location=7) in vec3 iP3; layout(location=8) in vec4 iB; uniform float uLay; uniform float uGreen;
#endif
#ifdef INST
layout(location=7) in vec3 iP; layout(location=8) in vec4 iQ; layout(location=9) in vec4 iS; layout(location=10) in vec4 iC; flat out float vHs; vec3 qr(vec4 q,vec3 v){return v+2.*cross(q.xyz,cross(q.xyz,v)+v*q.w);}
#endif
uniform mat4 uVP; uniform float uTime; uniform vec3 uEyeV; uniform vec2 uFade;
#ifdef SKIN
#ifdef CROWD
/* a whole crowd in one draw: bones come from a texture with one row per man, the rest from per-man attributes */
uniform sampler2D uBones; uniform float uSlot; layout(location=7) in vec4 iTint; layout(location=8) in vec4 iFace; layout(location=9) in vec2 iRow;
mat4 bone(float b){ int c=int(uSlot<0.?b+.5:uSlot)*3,r=int(iRow.x+.5); return transpose(mat4(texelFetch(uBones,ivec2(c,r),0),texelFetch(uBones,ivec2(c+1,r),0),texelFetch(uBones,ivec2(c+2,r),0),vec4(0,0,0,1))); }
#else
uniform mat4 uB[13]; mat4 bone(float b){return uB[int(b+.5)];}
#endif
#ifdef CROWD
flat out vec4 vTint; flat out vec4 vFace; flat out float vHat;
#define uTint iTint
#define uHat iRow.y
#else
uniform vec4 uTint; uniform float uHat; uniform vec3 uFace;
#endif
out vec3 vBP; out vec3 vBN; out vec3 vBT; out float vTs;
#endif
out vec3 vP; out vec3 vN; out vec3 vT; out vec2 vUV; out vec4 vC; flat out float vL; out vec4 vW;
void main(){ vec3 p=aP; vec3 n=aN.xyz, t=aT.xyz; vC=vec4(aC.rgb*(255./200.),aC.a); vL=aX.x>200.?floor(aN.w*127.+.25):aX.x; vUV=aUV; vW=aW; // rigid meshes carry layer and sway in the spare bytes
#ifdef SKIN
  mat4 m=bone(aX.z)*aW.x+bone(aX.w)*aW.y; vBP=aP; if(uHat>.5&&int(aX.z+.5)==2){ float k=smoothstep(1.650,1.685,p.y),q=uHat>1.5?.70:.84; p.xz=mix(p.xz,p.xz*q,k); p.y=mix(p.y,1.655+(p.y-1.655)*(q-.06),k); } /* hair flattens under a helmet */ if(int(aX.z+.5)==2&&aX.x>68.5){ /* no two skulls the same: jaw, cheekbones, nose, brow, length of face */
#ifdef CROWD
   float sd=iFace.y;
#else
   float sd=uFace.y;
#endif
   vec4 f=fract(sin(vec4(sd,sd+1.7,sd+3.1,sd+5.3)*vec4(12.99,78.23,37.72,93.99))*43758.5)-.5; float jaw=1.-smoothstep(1.555,1.605,p.y),chk=exp(-pow((p.y-1.605)/.022,2.)); p.x*=1.+f.x*.17*jaw+f.y*.11*chk; p.z*=1.+f.z*.07*jaw; float ns=exp(-pow(p.x/.014,2.)-pow((p.y-1.602)/.017,2.))*(1.-smoothstep(-.09,-.07,p.z)); p.z-=f.w*.013*ns; p.x*=1.+.55*f.x*ns; float br=exp(-pow((p.y-1.650)/.010,2.))*(1.-smoothstep(-.08,-.05,p.z)); p.z-=(f.y+.2)*.007*br; if(p.y<1.60)p.y+=(p.y-1.60)*f.z*.16*smoothstep(1.50,1.53,p.y); }
  vBN=n; vBT=t; vTs=aT.w; p=(m*vec4(p,1)).xyz; n=mat3(m)*n; t=mat3(m)*t; vC.rgb*=uTint.rgb;
#ifdef CROWD
  vTint=iTint;vFace=iFace;vHat=iRow.y;
#endif
#endif
#ifdef GRASS
  vec4 iP=vec4(iP3,uLay==24.?.62:.62+.35*iB.x),iQ=vec4(iB.y*6.2832,.62+.42*iB.x,iB.z,iB.w*1.2); float c=cos(iQ.x),s=sin(iQ.x); float fd=1.-smoothstep(uFade.x,uFade.y,distance(iP.xz,uEyeV.xz)); p*=vec3(iP.w,iQ.w*fd,iP.w); p=vec3(c*p.x-s*p.z,p.y,s*p.x+c*p.z); float w=aP.y*aP.y; float g=sin(uTime*1.3+iP.x*.13+iP.z*.11)*.5+sin(uTime*2.9+iP.x*.7+iP.z*.5)*.22; p.xz+=vec2(.8,.45)*(g+.35)*w*.38; vec3 bo=iP.xyz; p+=bo; vec2 aw=p.xz-uEyeV.xz; float ad=length(aw); p.y-=.0; if(ad<.8)p.xz+=normalize(aw+vec2(.001))*(.8-ad)*w; n=vec3(0,1,0); vC=vec4(iQ.yyy*mix(1.,.52,step(.9,uGreen))*mix(vec3(1.03,.98,.86),vec3(.90,1.02,.86),iQ.z),.45+.55*aP.y); vC.rgb*=mix(vec3(1),vec3(.50,.86,.42),uGreen); vL=uLay;
#endif
#ifdef INST
  { vec3 S=iS.xyz*8.; vec4 q=normalize(iQ); p=iP+qr(q,p*S); n=qr(q,normalize(n/S)); t=qr(q,normalize(t*S)); vHs=sign(aT.w); vC.rgb*=mix(vec3(1),iC.rgb*2.,step(.75,abs(aT.w))); vC.a*=iC.a; }
#endif
#ifdef SWAY
  float sw=max(aT.w-.006,0.); p.xz+=vec2(sin(uTime*1.1+aP.x*.4+aP.y*.3),cos(uTime*.9+aP.z*.4+aP.y*.35))*sw*.22+vec2(sin(uTime*4.+aP.x*3.+aP.z*2.))*sw*.03;
#endif
#ifdef FLAGW
  float fx=aUV.x; p.z+=sin(fx*7.-uTime*6.)*.16*fx+sin(fx*13.-uTime*9.+aUV.y*3.)*.05*fx; p.y+=sin(fx*5.-uTime*5.)*.05*fx-fx*fx*.12; n=normalize(vec3(-cos(fx*7.-uTime*6.)*.8*fx,0,1));
#endif
  vP=p; vN=n; vT=t; gl_Position=uVP*vec4(p,1); }
)";
static const char* FS_MAIN=R"(
uniform float uGreen; in vec3 vP; in vec3 vN; in vec3 vT; in vec2 vUV; in vec4 vC; flat in float vL; in vec4 vW;
#ifdef SKIN
in vec3 vBP; in vec3 vBN; in vec3 vBT; in float vTs; uniform sampler2DArray uCA,uCN; uniform float uTri;
#ifdef CROWD
flat in vec4 vTint; flat in vec4 vFace; flat in float vHat;
#define uTint vTint
#define uAmb vFace.w
#define uFace vFace.xyz
#define uHat vHat
#else
uniform float uAmb; uniform vec4 uTint; uniform float uHat; uniform vec3 uFace;
#endif
#endif
uniform sampler2DArray uA,uNm; uniform vec3 uEye,uSun,uSunC,uSky,uGrd,uFogC,uFogS,uFwd; uniform vec2 uFog; uniform vec4 uLP[6]; uniform vec3 uLC[6]; uniform int uNL;
#if SHADOW>0
uniform sampler2DArrayShadow uSh; uniform mat4 uShM[3]; uniform vec3 uShS; uniform float uShT;
#endif
out vec4 oC;
#ifdef INST
flat in float vHs; uniform float uScan;
#endif
float shadowAt(vec3 p,vec3 n,float d){
#if SHADOW>0
  int c=0; if(d>uShS.x)c=1; if(d>uShS.y)c=2; if(c>=SHADOW)return 1.; float bias=c==0?.03:c==1?.09:.2; vec4 q=uShM[c]*vec4(p+n*bias,1); vec3 s=q.xyz*.5+.5; if(s.z>1.||any(lessThan(s.xy,vec2(.002)))||any(greaterThan(s.xy,vec2(.998))))return 1.; float z=s.z-.0006; float r=0.;
#if SHADOW>1
  for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)r+=texture(uSh,vec4(s.xy+vec2(x,y)*uShT*1.1,float(c),z)); r/=9.;
#else
  r=texture(uSh,vec4(s.xy,float(c),z));
#endif
  float last=SHADOW==1?uShS.x:SHADOW==2?uShS.y:uShS.z; return mix(r,1.,smoothstep(last*.82,last,d));
#else
  return 1.;
#endif
}
/* a direction, whatever comes: a corner whose normals cancel out has none of its own, and dividing by nothing lights up half the screen */
vec3 nz(vec3 v,vec3 d){ float l=dot(v,v); return l>1e-12?v*inversesqrt(l):d; } vec3 side(vec3 t,vec3 n){ return nz(t-n*dot(t,n),nz(cross(n,abs(n.y)<.9?vec3(0,1,0):vec3(1,0,0)),vec3(1,0,0))); }
/* nothing leaves here that is not a colour. One bad pixel used to come out of the bloom as a glowing square */
vec3 colour(vec3 c){ float q=c.r+c.g+c.b; if(isnan(q)||isinf(q))return uFogC*.4; return clamp(c,vec3(0),vec3(40)); }
vec3 fogged(vec3 c,vec3 p){ vec3 v=p-uEye; float d=length(v); v/=max(d,.001); float hf=mix(1.,.55,clamp((p.y-1.)/14.,0.,1.)); float f=1.-exp(-pow(d*uFog.x*hf,1.35)); f=max(f,smoothstep(uFog.y*.72,uFog.y*.98,d)); vec3 fc=mix(uFogC,uFogS,pow(max(dot(v,uSun),0.),6.)*.8); return mix(c,fc,f); }
vec3 shade(vec3 alb,vec3 n,vec3 gn,float gloss,float ao,float cav,float trans){ vec3 V=uEye-vP; float d=length(V); V/=max(d,1e-4); float ndl=dot(n,uSun); float dif=max(ndl,0.); dif=mix(dif,max(ndl*.5+.5,0.),trans); float sh=0.; if(dif>0.)sh=shadowAt(vP,gn,dot(vP-uEye,uFwd)); 
  float a2=ao*ao; vec3 amb=mix(uGrd,uSky,n.y*.5+.5); amb+=uSunC*vec3(1.,.72,.50)*(.045*max(0.,.55-.55*n.y))+uFogS*.085*max(dot(n.xz,normalize(uSun.xz+vec2(1e-4))),0.); /* light off the ground, and from the bright side of the sky */ amb*=ao*cav; vec3 L=uSunC*dif*sh*mix(1.,min(1.,a2*2.2),.55);
#if SHADOW==0
 L*=smoothstep(.38,.80,ao); // no shadow maps: let baked sky visibility keep the sun out of rooms
#endif
 vec3 c=alb*(L+amb);
#ifdef SPEC
  vec3 h=nz(uSun+V,n); float pw=exp2(gloss*9.+1.); { /* where the surface turns faster than the pixels can follow, the shine is wider and duller instead of sparkling */ vec3 nx=dFdx(n),ny=dFdy(n); pw/=1.+pw*.5*min(dot(nx,nx)+dot(ny,ny),.35); } float fr=.04+.55*gloss*pow(clamp(1.-dot(n,V),0.,1.),5.); float sp=pow(max(dot(n,h),0.),pw)*(pw+2.)*.125; c+=uSunC*sh*min(sp,14.)*(fr+gloss*gloss*.10)*max(ndl,0.); vec3 r=reflect(-V,n); c+=mix(uGrd,uSky*1.5,smoothstep(-.25,.6,r.y))*ao*cav*(fr+gloss*gloss*.10);
#else
 c+=(amb+uSunC*sh*.35)*.055; // cheap sheen so dark metal is not a hole in the picture
#endif
  for(int i=0;i<uNL;i++){ vec3 l=uLP[i].xyz-vP; float q=length(l); if(q<uLP[i].w){ float k=1.-q/uLP[i].w; c+=alb*uLC[i]*k*k/(1.+q*q*.35)*max(dot(n,l/q)*.8+.2,0.); } } return c; }
vec3 lin(vec3 c){return c*c*(c*.35+.65);}
#ifdef NMAP
/* up close the same photograph comes back several times finer, measured against its own average: grain without a byte of memory */
float grain(vec2 uv,float L,float d,inout vec2 e){ float k=1.-smoothstep(2.5,9.,d); if(k<=0.)return 1.; vec3 q=vec3(uv*6.3+vec2(.37,.11),L); vec3 a=texture(uA,q).rgb,m=textureLod(uA,q,6.).rgb; e+=(texture(uNm,q).xy*2.-1.)*k*.65; float g=dot(a,vec3(.3,.6,.1))/max(dot(m,vec3(.3,.6,.1)),.03); return mix(1.,clamp(g,.45,1.7),k*.60); }
#endif
void main(){ vec3 gn=nz(vN,vec3(0,1,0)); vec3 n=gn;
#ifndef TERR
#ifdef SKIN
 if(uTri<-.5){ float L=vL-64.; bool skin=L>4.5; vec3 A=texture(uCA,vec3(vUV,L)).rgb; float gl=skin?.20:(L>2.5?.30:.07);
#ifdef NMAP
  vec2 e=texture(uCN,vec3(vUV,L)).xy*2.-1.; vec3 T=side(vT,gn),B=-cross(gn,T)*sign(vTs); n=nz(gn+T*e.x+B*e.y,gn);
#endif
  float ao=uAmb*mix(1.,vC.a,skin?.85:1.); vec3 al=lin(A)*uTint.rgb*(skin?vec3(.60,.62,.64):vec3(1)); float cav=1.; vec3 q=vBP; float g1=texture(uA,vec3(q.xy*2.7+q.z*1.9+uFace.y,1.)).g,g2=texture(uA,vec3(q.zy*7.+q.x*3.+uFace.y,1.)).g; float grime=smoothstep(.18,.42,g1);
  if(skin){ float ax=abs(q.x); al=mix(vec3(dot(al,vec3(.33))),al,.78); // sun-tired, not rosy
   float jaw=(1.-smoothstep(1.560,1.582,q.y))*(1.-smoothstep(-.045,.015,q.z))*smoothstep(1.475,1.51,q.y),lip=(1.-smoothstep(.022,.030,ax))*(1.-smoothstep(1.586,1.592,q.y))*(1.-smoothstep(-.108,-.095,q.z)),mouth=(1.-smoothstep(.020,.027,ax))*(1.-smoothstep(.007,.0105,abs(q.y-1.5665)))*(1.-smoothstep(-.112,-.10,q.z)); float st=max(jaw,lip)*(1.-mouth*.9)*uFace.x*(.62+.75*texture(uA,vec3(q.xy*31.+q.z*17.,2.)).r); al*=mix(vec3(1),vec3(.20,.21,.24),clamp(st,0.,.80)*step(1.44,q.y));
   vec2 e=vec2((ax-.031)/.021,(q.y-1.634)/.0135); float eye=exp(-dot(e,e))*(1.-smoothstep(-.09,-.06,q.z)); al*=1.-.30*eye*smoothstep(.2,.7,length(e)); al*=mix(vec3(1),vec3(.62,.52,.42),grime*uFace.z*(q.y>1.44?.55:.8)); float smear=smoothstep(.22,.34,texture(uA,vec3(q.x*3.+q.y*2.2+uFace.y,q.y*1.1-q.z*2.,1.)).g)*uFace.z; al=mix(al,vec3(.052,.043,.030),smear*(q.y>1.44?.62:.80)); al*=.84+.28*g2; { /* nobody here has slept: hollows under the eyes and in the cheeks, a line from nose to mouth, darker lids, lips gone dry */ float fr=1.-smoothstep(-.085,-.055,q.z); vec2 b1=vec2((ax-.031)/.017,(q.y-1.6175)/.0075),b2=vec2((ax-.050)/.016,(q.y-1.583)/.022); float ln=abs(ax-.021-(1.598-q.y)*.42); float fold=(1.-smoothstep(.0,.0045,ln))*smoothstep(1.565,1.575,q.y)*(1.-smoothstep(1.592,1.602,q.y)); al*=mix(vec3(1),vec3(.66,.56,.56),clamp(exp(-dot(b1,b1))*fr,0.,1.)); al*=1.-.24*exp(-dot(b2,b2))*fr-.26*fold*fr; } gl=.19+.16*smoothstep(1.60,1.67,q.y)-.10*grime; cav=.86+.28*g2;
   if(uHat>.5)ao*=mix(1.,.50,smoothstep(1.592,1.668,q.y)*(1.-smoothstep(-.05,.05,q.z))); // the brim keeps the sky off the brow
  } else { if(uTint.a>1.5){ float tx=smoothstep(.0,.035,dot(lin(A),vec3(.33))); float leg=1.-smoothstep(.955,.975,q.y); vec3 cl=mix(uTint.rgb,uTint.a>2.5?vec3(.17,.14,.10):vec3(.030,.030,.034),leg); al=cl*(.80+.30*tx); } /* civilian clothes: plain dyed cloth */ float lum=dot(al,vec3(.3,.59,.11)); if(L<2.5){ float wv=texture(uA,vec3((abs(vBN.x)>.6?q.zy:q.xy)*9.,15.)).g; al=mix(vec3(lum)*vec3(1.05,1.,.90),al,uTint.a>1.5?.95:.66)*(.62+1.05*wv); float low=(1.-smoothstep(.08,.62,q.y)); al=mix(al,vec3(.105,.072,.046)*(.7+g2),clamp(low*(.35+.65*grime)*.75+grime*.30,0.,.85)*min(1.,uFace.z+.35)); float sweat=smoothstep(.20,.36,g1)*smoothstep(1.02,1.30,q.y)*(1.-smoothstep(.05,.24,abs(q.x))); al*=1.-.46*sweat; float pit=exp(-dot(vec2((abs(q.x)-.185)/.075,(q.y-1.33)/.11),vec2((abs(q.x)-.185)/.075,(q.y-1.33)/.11))); al*=1.-.42*pit; gl=.04+.16*max(sweat,pit); } else al*=(.80+.4*g2)*.90;
   /* days of it: caked up the shins with an edge, ground into knees, elbows and seat, thrown up the front in spots */
   vec3 md=lin(texture(uA,vec3(q.xy*3.1+q.z*2.3,1.)).rgb)*vec3(.66,.60,.52); float g4=texture(uA,vec3(q.xy*5.3+vec2(q.z*4.1,uFace.y*3.),1.)).g; float top=.16+.58*smoothstep(.20,.40,g1)*uFace.z+.22*smoothstep(.22,.38,g4); float cake=1.-smoothstep(top-.018,top+.018,q.y+(g2-.3)*.75); vec2 kn=vec2((abs(q.x)-.115)/.085,(q.y-.50)/.115); float knee=exp(-dot(kn,kn))*(1.-smoothstep(-.02,.05,q.z)); float seat=exp(-pow((q.y-.90)/.12,2.))*smoothstep(.04,.11,q.z)*.8; float arm=smoothstep(.40,.56,abs(q.x))*smoothstep(.17,.34,g1)*.85; float g5=texture(uA,vec3(q.xy*8.7+vec2(uFace.y*7.,q.z*6.),1.)).g; float spl=smoothstep(.315,.35,g5)*smoothstep(.24,.31,g4)*(1.-smoothstep(1.10,1.60,q.y)); float mud=clamp(max(max(cake,knee),max(max(seat,arm),spl))*(L<2.5||q.y<.20?1.:.78)*min(1.,uFace.z+.25),0.,1.); al=mix(al,md*(.72+.75*g2),mud*.93); float wet=mud*(1.-smoothstep(.10,.55,q.y)); al*=1.-.34*wet; gl=mix(gl,.05+.20*wet,mud); cav*=1.-.22*mud*(1.-g2); }
  vec3 c=shade(al,n,gn,gl,ao,cav,skin?.16:.05); vec3 V=normalize(uEye-vP); float nv=max(dot(n,V),0.); if(skin){ float d=dot(gn,uSun); c+=al*vec3(.55,.16,.09)*uSunC*clamp(d+.45,0.,1.)*clamp(.45-d,0.,1.)*.55*ao; } else c+=al*mix(uGrd,uSky,.7)*pow(clamp(1.-nv,0.,1.),3.)*.30*ao; oC=vec4(colour(fogged(c,vP)),1); return; }
 if(uTri>.5){ vec3 bn=nz(vBN,vec3(0,1,0)); vec3 w=abs(bn); w=pow(w,vec3(6.)); w/=w.x+w.y+w.z; vec3 q=vBP*uTri; vec4 A=texture(uA,vec3(q.zy,vL))*w.x+texture(uA,vec3(q.xz,vL))*w.y+texture(uA,vec3(q.xy,vL))*w.z; float gl=.12,cav=1.;
#ifdef NMAP
  vec4 Nx=texture(uNm,vec3(q.zy,vL)),Ny=texture(uNm,vec3(q.xz,vL)),Nz=texture(uNm,vec3(q.xy,vL)); vec3 T=side(vT,gn),B=cross(gn,T); // bumps are blended in the sculpt's own space, then carried by the bone
  vec2 ex=Nx.xy*2.-1.,ey=Ny.xy*2.-1.,ez=Nz.xy*2.-1.; vec3 d=vec3(0,ex.y,ex.x)*w.x+vec3(ey.x,0,ey.y)*w.y+vec3(ez.x,ez.y,0)*w.z; vec3 bt=side(vBT,bn),bb=cross(bn,bt); n=nz(gn+(T*dot(d,bt)+B*dot(d,bb))*.95,gn); gl=Nx.z*w.x+Ny.z*w.y+Nz.z*w.z; cav=Nx.w*w.x+Ny.w*w.y+Nz.w*w.z;
#endif
  float ao=uAmb*vC.a; float tr=vL==16.?.30:.10; vec3 al=lin(A.rgb)*vC.rgb; vec3 c=shade(al,n,gn,gl,ao,cav,tr); vec3 V=normalize(uEye-vP); float rim=pow(clamp(1.-dot(n,V),0.,1.),3.); if(vL==16.){ float bl=clamp(dot(gn,uSun)*2.+.6,0.,1.)*clamp(.8-dot(gn,uSun)*1.6,0.,1.); c+=al*vec3(.7,.24,.14)*uSunC*bl*.07*ao; } else if(vL==14.||vL==15.||vL==20.||(vL>33.5&&vL<36.5))c+=al*mix(uGrd,uSky,.7)*rim*.9*ao; oC=vec4(colour(fogged(c,vP)),1); return; }
#endif
#ifdef SKIN
 if(vL==59.&&uHat>.5&&vBP.y>1.664)discard; /* whatever would come through a hat stays under it */
#endif
 vec4 A=texture(uA,vec3(vUV,vL));
#ifdef CUT
 if(A.a<.45)discard;
#endif
 float gloss=.12,cav=1.;
#ifdef NMAP
 vec4 N=texture(uNm,vec3(vUV,vL)); vec3 T=side(vT,gn),B=cross(gn,T);
#ifdef INST
 B*=vHs;
#endif
 vec2 e=N.xy*2.-1.;
#if !defined(CUT) && !defined(SKIN)
#ifdef INST
 if(uScan<.5)
#endif
 A.rgb*=sqrt(grain(vUV,vL,distance(vP,uEye),e));
#endif
 n=nz(gn*max(.2,sqrt(max(0.,1.-dot(e,e))))+T*e.x+B*e.y,gn); gloss=N.z; cav=N.w;
#endif
#ifdef CUT
 if(!gl_FrontFacing&&n.y<.3){gn=-gn;n=-n;} float tr=.65;
#else
 float tr=0.;
#endif
 float ao=vC.a;
#ifdef SKIN
 ao*=uAmb;
#endif
 vec3 base=lin(A.rgb)*vC.rgb;
#ifdef SKIN
 /* a rifle that has been carried for years: edges rubbed to the metal, wood gone dark where hands hold it, dirt where no rag reaches */
 if(vL==17.||vL==18.||vL==19.){ vec3 q=vBP; float a1=texture(uA,vec3(q.zy*7.+q.x*5.,1.)).g,a2=texture(uA,vec3(q.zy*23.+q.x*19.,4.)).g,a3=texture(uA,vec3(q.zy*vec2(3.1,41.)+q.x*13.,4.)).g; float m1=textureLod(uA,vec3(.5,.5,1.),9.).g,m4=textureLod(uA,vec3(.5,.5,4.),9.).g; float nz=clamp((a1/m1-1.)*1.5+.5,0.,1.),nf=clamp((a2/m4-1.)*1.7+.5,0.,1.),ns=clamp((a3/m4-1.)*2.+.5,0.,1.); float hold=exp(-pow((q.z+.02)/.10,2.))+.8*exp(-pow((q.z+.31)/.11,2.)); float pit=1.-smoothstep(.35,.80,ao*cav); float ed=clamp(vTs*2.,0.,1.);
  float chip=smoothstep(.40,.66,ed*(.50+.55*nf)+.10*nz*ed)*.88; float scr=smoothstep(.72,.95,ns)*smoothstep(.45,.80,nz)*.8; float dl=dot(base,vec3(.3,.59,.11));
  if(vL==17.){ float rub=clamp(hold*(.25+.6*nz)*.55,0.,.6); base=mix(vec3(dl)*vec3(1.02,1.,.97),vec3(.165,.160,.150),rub*.55)*(.72+.55*nf); base=mix(base,vec3(.46,.45,.43)*(.75+.5*nf),clamp(chip*.92+scr*.55,0.,1.)); float rust=smoothstep(.66,.95,(1.-nz)*.62+pit*.55)*(1.-chip); base=mix(base,vec3(.105,.048,.022)*(.6+.8*nf),rust*.62); gloss=mix(.20+.07*nf,.47,max(chip,scr*.6)); gloss=mix(gloss,.05,rust); }
  else if(vL==18.){ base=vec3(dl)*vec3(1.03,1.,.94)*(.78+.5*nf); base=mix(base,vec3(.105,.102,.094),clamp(chip*.75+scr*.7,0.,.85)); base*=1.-.18*clamp(hold,0.,1.)*nz; gloss=.07+.07*hold*nz; }
  else { base=mix(vec3(dl),base,.80)*(.66+.62*nf); base*=1.-.46*clamp(hold*(.45+.8*nz),0.,1.); base=mix(base,vec3(.27,.165,.085)*(.7+.5*nf),clamp(chip*.80,0.,1.)); base=mix(base,vec3(.022,.014,.009),scr*.70); base=mix(base,base*vec3(.45,.42,.40),smoothstep(.62,.85,1.-nz)*.7); gloss=.10+.10*clamp(hold,0.,1.)*(1.-chip); }
  base=mix(base,lin(texture(uA,vec3(q.zy*4.+q.x*3.,1.)).rgb)*vec3(.62,.56,.48),clamp(pit*(.35+.6*nz)+.10*smoothstep(.60,.90,nz),0.,.72)); gloss*=1.-.75*pit; }
#endif
 vec3 col=shade(base,n,gn,gloss,ao,cav,tr);
#if defined(SKIN) && defined(SPEC)
 if(vL==17.||vL==18.){ vec3 V=normalize(uEye-vP),r=reflect(-V,n); float fr=pow(clamp(1.-dot(n,V),0.,1.),4.); col+=mix(uGrd*.8,uSky*1.4,smoothstep(-.3,.5,r.y))*ao*ao*cav*(vL==17.?(.020+.16*fr)*(gloss*2.2):.006+.035*fr); }
#endif
 oC=vec4(colour(fogged(col,vP)),1);
#else
 vec2 u=vP.xz*.52; vec4 w=vW/max(vW.x+vW.y+vW.z+vW.w,1.); vec4 a0=mix(texture(uA,vec3(u,0.)),texture(uA,vec3(u*1.3,57.)),uGreen),a1=texture(uA,vec3(u*.9,1.)),a2=texture(uA,vec3(u*.8,2.)),a3=texture(uA,vec3(u*.6,3.)); float gloss=.1,cav=1.; vec4 k=w;
#ifdef NMAP
 vec4 n0=texture(uNm,vec3(u,0.)),n1=texture(uNm,vec3(u*.9,1.)),n2=texture(uNm,vec3(u*.8,2.)),n3=texture(uNm,vec3(u*.6,3.)); k=w*(vec4(n0.w,n1.w,n2.w,n3.w)*1.6-.55); k=max(k-max(max(k.x,k.y),max(k.z,k.w))+.22,0.); 
#endif
 k/=max(k.x+k.y+k.z+k.w,1e-3); vec3 al=lin(a0.rgb*k.x+a1.rgb*k.y+a2.rgb*k.z+a3.rgb*k.w); float mac=texture(uA,vec3(vP.xz*.021,1.)).g; al*=mix(.62,1.45,smoothstep(.2,.5,mac));
#ifdef NMAP
 vec4 N=n0*k.x+n1*k.y+n2*k.z+n3*k.w; vec2 e=N.xy*2.-1.; { float top=max(max(k.x,k.y),max(k.z,k.w)),Lg=top==k.x?0.:top==k.y?1.:top==k.z?2.:3.; al*=grain(u*.73,Lg,distance(vP,uEye),e); } n=nz(gn+vec3(e.x,0,e.y)*.95,gn); gloss=N.z; cav=N.w; float wet=k.y+k.z*.6; gloss=mix(gloss,.55,wet*smoothstep(.62,.45,N.w)*.8);
#endif
 oC=vec4(colour(fogged(shade(al,n,gn,gloss,vC.a,cav,0.),vP)),1);
#endif
}
)";
static const char* VS_DEPTH=R"(
layout(location=0) in vec3 aP; layout(location=1) in vec4 aN; layout(location=3) in vec2 aUV; layout(location=5) in vec4 aX; layout(location=6) in vec4 aW; uniform mat4 uVP;
#ifdef SKIN
#ifdef CROWD
/* a whole crowd in one draw: bones come from a texture with one row per man, the rest from per-man attributes */
uniform sampler2D uBones; uniform float uSlot; layout(location=7) in vec4 iTint; layout(location=8) in vec4 iFace; layout(location=9) in vec2 iRow;
mat4 bone(float b){ int c=int(uSlot<0.?b+.5:uSlot)*3,r=int(iRow.x+.5); return transpose(mat4(texelFetch(uBones,ivec2(c,r),0),texelFetch(uBones,ivec2(c+1,r),0),texelFetch(uBones,ivec2(c+2,r),0),vec4(0,0,0,1))); }
#else
uniform mat4 uB[13]; mat4 bone(float b){return uB[int(b+.5)];}
#endif
#endif
#ifdef INST
layout(location=7) in vec3 iP; layout(location=8) in vec4 iQ; layout(location=9) in vec4 iS; vec3 qr(vec4 q,vec3 v){return v+2.*cross(q.xyz,cross(q.xyz,v)+v*q.w);}
#endif
out vec2 vUV; flat out float vL;
void main(){ vec3 p=aP;
#ifdef SKIN
 p=((bone(aX.z)*aW.x+bone(aX.w)*aW.y)*vec4(p,1)).xyz;
#endif
#ifdef INST
 p=iP+qr(normalize(iQ),p*iS.xyz*8.);
#endif
 vUV=aUV; vL=aX.x>200.?floor(aN.w*127.+.25):aX.x; gl_Position=uVP*vec4(p,1); }
)";
static const char* FS_DEPTH=R"(
in vec2 vUV; flat in float vL; uniform sampler2DArray uA; void main(){
#ifdef CUT
 if(texture(uA,vec3(vUV,vL)).a<.45)discard;
#endif
}
)";
static const char* VS_FS=R"(out vec2 vUV; void main(){ vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2); vUV=p; gl_Position=vec4(p*2.-1.,SKYZ,1); })";
static const char* FS_SKY=R"(
in vec2 vUV; out vec4 oC; uniform mat4 uIV; uniform vec2 uTan; uniform vec3 uSun,uSunC,uZen,uFogC,uFogS; uniform sampler2D uCl; uniform float uTime,uCloud,uNight;
float h2(vec2 p){return fract(sin(dot(p,vec2(12.9898,78.233)))*43758.5453);}
void main(){ vec3 d=normalize(mat3(uIV)*vec3((vUV*2.-1.)*uTan,-1)); float y=max(d.y,0.); float s=max(dot(d,uSun),0.); vec3 hz=mix(uFogC,uFogS,pow(s,6.)*.8); vec3 c=mix(hz,uZen,1.-exp(-y*3.8)); 
 if(uNight>.01&&d.y>0.){ vec2 q=d.xz/(d.y+.25)*210.; float st=h2(floor(q)); c+=vec3(.7,.8,1.)*step(.9965,st)*(1.-length(fract(q)-.5)*1.6)*uNight*.5*smoothstep(.05,.3,y); }
 vec2 p=d.xz/(d.y+.12)*.16; vec2 wv=vec2(uTime*.0011,uTime*.0005); float a=texture(uCl,p*.55+wv).r,b=texture(uCl,p*1.7+wv*2.2).g; float dn=a*.72+b*.28; float cv=smoothstep(.62-uCloud*.38,.92-uCloud*.25,dn+.08*uCloud)*smoothstep(.0,.16,y); float th=smoothstep(.45,.85,dn); vec3 cc=mix(uFogC*1.25+uSunC*.10,uZen*.65+uFogC*.35,th*.8)+uSunC*pow(s,5.)*.22*(1.-th*.7); 
 c+=uSunC*(smoothstep(.9994,.9998,s)*18.+pow(s,180.)*.7+pow(s,18.)*.10)*(1.-cv*.92); c=mix(c,cc,cv*.93); oC=vec4(c,1); }
)";
static const char* VS_SPR=R"(
layout(location=0) in vec4 iP; layout(location=1) in vec4 iC; layout(location=2) in vec4 iR; layout(location=3) in vec4 iD; uniform mat4 uVP; uniform vec3 uEye,uR,uU; out vec2 vUV; out vec4 vC; flat out vec2 vL; out vec3 vP; out vec4 vS;
void main(){ vec2 q=vec2(gl_VertexID&1,gl_VertexID>>1)*2.-1.; vUV=q*.5+.5; vec3 p; if(dot(iD.xyz,iD.xyz)>1e-6){ vec3 v=normalize(iP.xyz-uEye); vec3 s=normalize(cross(iD.xyz,v)); p=iP.xyz+iD.xyz*q.x*.5+s*q.y*iP.w; } else { float c=cos(iR.x),s=sin(iR.x); vec2 r=vec2(c*q.x-s*q.y,s*q.x+c*q.y)*iP.w; p=iP.xyz+uR*r.x+uU*r.y; } vC=iC; vL=iR.yz; vP=p; gl_Position=uVP*vec4(p,1); vS=gl_Position; }
)";
static const char* FS_SPR=R"(
in vec2 vUV; in vec4 vC; flat in vec2 vL; in vec3 vP; in vec4 vS; out vec4 oC; uniform sampler2DArray uS; uniform vec3 uLit,uFogC,uEye; uniform vec2 uFog; uniform sampler2D uD; uniform vec2 uNF; uniform float uSoft;
void main(){ vec4 t=texture(uS,vec3(vUV,vL.x)); float a=t.a*vC.a; vec3 c=t.rgb*vC.rgb; float d=distance(vP,uEye); if(vL.y<.5){ c*=uLit; float f=1.-exp(-pow(d*uFog.x,1.35)); c=mix(c,uFogC,f); } 
 if(uSoft>0.){ float zl=texture(uD,vS.xy/vS.w*.5+.5).r; a*=clamp((zl-vS.w)/uSoft,0.,1.)*smoothstep(.1,.7,vS.w+vL.y); } oC=vec4(c*a,a*(1.-vL.y)); }
)";
static const char* FS_FAR=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uD; uniform vec2 uNF; void main(){ float z=texture(uD,vUV).r; oC=vec4(uNF.x*uNF.y/(uNF.y-z*(uNF.y-uNF.x)),0,0,1); })";
static const char* VS_DEC=R"(layout(location=0) in vec3 aP; layout(location=1) in vec4 aU; uniform mat4 uVP; out vec4 vU; out vec3 vP; void main(){vU=aU;vP=aP;gl_Position=uVP*vec4(aP,1);gl_Position.z-=.0004*gl_Position.w;})";
static const char* FS_DEC=R"(in vec4 vU; in vec3 vP; out vec4 oC; uniform sampler2DArray uS; uniform vec3 uEye; uniform vec2 uFog; void main(){ vec4 t=texture(uS,vec3(vU.xy,vU.z)); float d=distance(vP,uEye); float a=t.a*vU.w*exp(-pow(d*uFog.x,1.35)); oC=vec4(mix(vec3(1),t.rgb,a),1); if(vU.z<4.5&&vU.z>2.5)oC=vec4(mix(vec3(1),t.rgb*vec3(.32,.05,.04),a),1); if(vU.z<2.5)oC=vec4(vec3(1.-a),1); })";
static const char* FS_DOWN=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uT; uniform vec2 uPx; uniform float uTh; /* on the way in, a lone bright speck counts for no more than its neighbours: what it says changes with every step you take */ vec4 tap(vec2 u,float w){ vec3 c=texture(uT,u).rgb; float q=c.r+c.g+c.b; if(isnan(q)||isinf(q))return vec4(0); c=clamp(c,vec3(0),vec3(24)); if(uTh>0.)w/=1.+max(c.r,max(c.g,c.b))*.35; return vec4(c*w,w); }
void main(){ vec4 t=tap(vUV,.25); for(int i=0;i<4;i++){vec2 o=vec2((i&1)*2-1,(i>>1)*2-1);t+=tap(vUV+o*uPx,.1875);} vec3 c=t.rgb/max(t.w,1e-4); if(uTh>0.){float l=max(c.r,max(c.g,c.b));c*=smoothstep(uTh*.5,uTh*1.8,l);} oC=vec4(c,1); })";
static const char* FS_UP=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uT; uniform vec2 uPx; uniform float uK; void main(){ vec3 c=texture(uT,vUV).rgb*4.; for(int i=0;i<4;i++){vec2 o=vec2((i&1)*2-1,(i>>1)*2-1);c+=texture(uT,vUV+o*uPx).rgb; vec2 q=i<2?vec2((i*2-1)*2,0):vec2(0,((i-2)*2-1)*2);c+=texture(uT,vUV+q*uPx).rgb*2.;} oC=vec4(c/16.*uK,1); })";
static const char* FS_AO=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uD; uniform vec2 uNF,uTan,uPx; uniform float uMode; uniform sampler2D uT;
float lz(vec2 u){float z=texture(uD,u).r; if(z<.08)return 1e5; return uNF.x*uNF.y/(uNF.y-z*(uNF.y-uNF.x));} vec3 vp(vec2 u,float z){return vec3((u*2.-1.)*uTan*z,-z);}
void main(){ if(uMode>.5){ float s=0.; for(int y=-2;y<2;y++)for(int x=-2;x<2;x++)s+=texture(uT,vUV+(vec2(x,y)+.5)*uPx).r; oC=vec4(s/16.); return; }
 float z=lz(vUV); if(z>140.){oC=vec4(1);return;} vec3 p=vp(vUV,z); vec3 a=dFdx(p),b=dFdy(p); vec2 e=uPx; float zr=lz(vUV+vec2(e.x,0)),zl=lz(vUV-vec2(e.x,0)),zu=lz(vUV+vec2(0,e.y)),zd=lz(vUV-vec2(0,e.y)); a=abs(zr-z)<abs(zl-z)?vp(vUV+vec2(e.x,0),zr)-p:p-vp(vUV-vec2(e.x,0),zl); b=abs(zu-z)<abs(zd-z)?vp(vUV+vec2(0,e.y),zu)-p:p-vp(vUV-vec2(0,e.y),zd); vec3 n=normalize(cross(a,b)); float R=.7; float r=R/z/uTan.y*.5; r=min(r,.18); float an=fract(sin(dot(floor(mod(gl_FragCoord.xy,4.)),vec2(12.98,78.23)))*43758.5)*6.283; float o=0.; for(int i=0;i<12;i++){ float q=(float(i)+.5)/12.; float t=an+float(i)*2.4; vec2 u=vUV+vec2(cos(t)*uTan.y/uTan.x,sin(t))*r*sqrt(q); vec3 s=vp(u,lz(u))-p; float l=length(s); o+=max(dot(n,s)/max(l,.01)-.12,0.)*smoothstep(R*1.6,R*.3,l); } oC=vec4(clamp(1.-o/12.*2.6,0.,1.)); })";
static const char* FS_SHAFT=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uD,uT; uniform vec2 uSp; void main(){ vec2 d=(uSp-vUV)/24.; vec2 u=vUV; float w=1.; vec3 s=vec3(0); for(int i=0;i<24;i++){ u+=d; if(texture(uD,u).r>.99999)s+=min(texture(uT,u).rgb,vec3(3.))*w; w*=.93; } oC=vec4(s/24.,1); })";
static const char* FS_POST=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uT,uBl,uAoT,uSf,uD,uSoftT; uniform float uExp,uBloom,uAoK,uSfK,uTime,uGrain,uAds,uHurt,uLow,uFlash,uDown; uniform int uLook; uniform vec3 uSfC,uTone; uniform vec2 uNF; uniform float uAsp;
vec3 film(vec3 x){x=max(x-.003,0.);return (x*(6.2*x+.5))/(x*(6.2*x+1.7)+.06);}
void main(){ vec3 c=max(texture(uT,vUV).rgb,vec3(0)); float z=texture(uD,vUV).r; bool vm=z<.08; 
 if(uAoK>0.&&!vm&&z<.99999){ float d=uNF.x*uNF.y/(uNF.y-z*(uNF.y-uNF.x)); c*=mix(1.,texture(uAoT,vUV).r,uAoK*exp(-d*.02)); }
 vec2 e=(vUV-.5)*vec2(uAsp,1); float ed=length(e); if(uAds>0.){ float k=0.; if(vm)k=smoothstep(.03,.0,z)*.0+smoothstep(.10,.34,ed)*uAds; else k=smoothstep(.38,.85,ed)*uAds*.75; c=mix(c,texture(uSoftT,vUV).rgb,k); } if(uHurt+uDown>0.)c=mix(c,texture(uSoftT,vUV).rgb,clamp((uHurt+uDown)*smoothstep(.2,.8,ed),0.,1.));
 c+=texture(uBl,vUV).rgb*uBloom; if(uSfK>0.)c+=texture(uSf,vUV).rgb*uSfK*uSfC; c*=uExp*(1.-.42*smoothstep(.45,1.15,ed)); c+=uFlash*vec3(1.,.95,.85)*2.; c=film(c); float l=dot(c,vec3(.3,.59,.11));
 if(uLook==0){ /* 2008: half the colour, a dark middle, one tint to a map - and nothing vivid but fire */ float hot=smoothstep(.34,.72,c.r-min(c.g,c.b))*smoothstep(.45,.9,c.r); vec3 q=mix(vec3(l),c,mix(.36,1.05,hot)); q*=mix(uTone,vec3(1.),.45*smoothstep(.55,1.,l)*(1.-hot)+hot); q=pow(max(q,0.),vec3(1.50)); q=mix(q,q*q*(3.-2.*q),.52); c=q*1.19+uTone*.010; }
 else if(uLook==1){ c=mix(vec3(l),c,.56); c*=vec3(1.10,1.0,.80); c=mix(c,c*c*(3.-2.*c),.85); c=c*.97+vec3(.012,.008,.0); }
 else if(uLook==2){ c=mix(vec3(l),c,.92); c*=vec3(1.06,1.01,.90); c=mix(c,c*c*(3.-2.*c),.12); c=c*.95+.025; }
 else { c=mix(vec3(l),c,.90); c=mix(c*vec3(.94,1.,1.05),c*vec3(1.035,1.005,.94),smoothstep(.08,.70,l)); c=mix(c,c*c*(3.-2.*c),.38); }
 float g=fract(sin(dot(gl_FragCoord.xy+fract(uTime)*91.7,vec2(12.9898,78.233)))*43758.5453)-.5; c+=g*uGrain*(1.1-l); c=mix(c,vec3(dot(c,vec3(.33)))*vec3(1.05,.78,.74),clamp(uLow*.75+uDown*.6,0.,.9)); c=mix(c,vec3(.34,.015,.01)*(.5+l),clamp(uHurt,0.,1.)*smoothstep(.28,.95,ed)*.85); c*=1.-uDown*.55*smoothstep(.2,.9,ed); oC=vec4(c,dot(c,vec3(.299,.587,.114))); })";
static const char* FS_FXAA=R"(in vec2 vUV; out vec4 oC; uniform sampler2D uT; uniform vec2 uPx; uniform float uOn; void main(){ vec4 m=texture(uT,vUV); if(uOn<.5){oC=vec4(m.rgb,1);return;} float a=texture(uT,vUV+uPx*vec2(-1,-1)).a,b=texture(uT,vUV+uPx*vec2(1,-1)).a,c=texture(uT,vUV+uPx*vec2(-1,1)).a,d=texture(uT,vUV+uPx*vec2(1,1)).a; float mn=min(m.a,min(min(a,b),min(c,d))),mx=max(m.a,max(max(a,b),max(c,d))); if(mx-mn<max(.03,mx*.10)){ oC=vec4(clamp(m.rgb*(1.+(m.a*4.-a-b-c-d)*.62/(m.a+.15)),0.,1.),1); return; } /* flat areas get a little edge back */ vec2 dir=vec2(-((a+b)-(c+d)),(a+c)-(b+d)); float rd=max((a+b+c+d)*.03,.0078); dir=clamp(dir/(min(abs(dir.x),abs(dir.y))+rd),-8.,8.)*uPx; vec3 A=.5*(texture(uT,vUV+dir*(1./3.-.5)).rgb+texture(uT,vUV+dir*(2./3.-.5)).rgb); vec3 B=A*.5+.25*(texture(uT,vUV-dir*.5).rgb+texture(uT,vUV+dir*.5).rgb); float lb=dot(B,vec3(.299,.587,.114)); oC=vec4(lb<mn||lb>mx?A:B,1); })";
static const char* VS_UI=R"(layout(location=0) in vec4 aP; layout(location=1) in vec4 aC; layout(location=2) in float aM; uniform vec2 uS; out vec2 vU; out vec4 vC; flat out float vM; void main(){vU=aP.zw;vC=aC;vM=aM;gl_Position=vec4(aP.x/uS.x*2.-1.,1.-aP.y/uS.y*2.,0,1);})";
static const char* FS_UI=R"(in vec2 vU; in vec4 vC; flat in float vM; out vec4 oC; uniform sampler2D uT; void main(){ float a=vM>.5?smoothstep(.12,.80,texture(uT,vU).r):1.; oC=vec4(vC.rgb,vC.a*a); })";

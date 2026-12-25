#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#include <new>
#include <cstring>
#include <cstdlib>
// pictures are unpacked through new, so on Windows the big ones go straight back to the system
static void*picNew(size_t n){return ::operator new(n,std::nothrow);} static void*picGrow(void*p,size_t o,size_t n){void*q=picNew(n);if(q&&p){memcpy(q,p,o<n?o:n);::operator delete(p);}return q;}
#define STBI_MALLOC(n) picNew(n)
#define STBI_FREE(p) ::operator delete(p)
#define STBI_REALLOC_SIZED(p,o,n) picGrow(p,o,n)
#define STBI_NO_THREAD_LOCALS
#include "stb_image.h"
#include "people.h"
void releasePages(const void*p,size_t n);
#include <cstring>
#include <cstdio>
#include <thread>
#include <atomic>
#ifdef KESTREL_ASM
extern "C" { extern const u8 k_people[]; extern const u32 k_people_size; } // incbin'd by kestrel.asm
#endif
static M4 fr(V3 a,V3 b,V3 h){ V3 y=norm(b-a),x=norm(h-y*dot(h,y)); return basis(x,y,cross(x,y),a); }
static const int SEG[B_COUNT][2]={{J_PELVIS,J_CHEST},{J_CHEST,J_NECK},{J_NECK,J_HEAD},{J_SHL,J_ELL},{J_SHR,J_ELR},{J_ELL,J_WRL},{J_ELR,J_WRR},{J_HIPL,J_KNL},{J_HIPR,J_KNR},{J_KNL,J_ANL},{J_KNR,J_ANR},{J_ANL,J_TOL},{J_ANR,J_TOR}};
constexpr int NJ=J_COUNT+6;
struct Raw{ V3 j[NJ]; LodMesh m; };
// carry a baked person onto the game's skeleton: every bone segment keeps its girth and stretches to its new length
static void retarget(Raw&r,float&eyeY){ static const V3 X(1,0,0),Zb(0,0,1); float s=(BIND[J_HEAD].y)/r.j[J_HEAD].y; M4 A[B_COUNT]; for(int k=0;k<B_COUNT;k++){ V3 a=r.j[SEG[k][0]],b=r.j[SEG[k][1]],c=BIND[SEG[k][0]],d=BIND[SEG[k][1]]; V3 h=k<3||k>8+2?X:Zb; if(k>=B_THL&&k<=B_SHR)h=X; float ly=k==B_HEAD||k>=B_FTL?s:len(d-c)/len(b-a); A[k]=fr(c,d,h)*scaleM(s,ly,s)*rigidInv(fr(a,b,h)); if(k==B_HEAD){ eyeY=1.632f; A[k]=translate({0,eyeY-xfp(A[k],b).y,0})*A[k]; } }
  for(auto&v:r.m.v){ float w1=v.w[1]/255.f; int a=v.x[2]%B_COUNT,b=v.x[3]%B_COUNT; v.p=lerp(xfp(A[a],v.p),xfp(A[b],v.p),w1); V3 n(v.n[0],v.n[1],v.n[2]),t(v.t[0],v.t[1],v.t[2]); int8_t sg=v.t[3]; packn(v.n,norm(lerp(xfd(A[a],n),xfd(A[b],n),w1)));packn(v.t,norm(lerp(xfd(A[a],t),xfd(A[b],t),w1)));v.t[3]=sg; } if(eyeY>0){ float cr=0; for(auto&v:r.m.v)if(v.x[2]==B_HEAD)cr=std::max(cr,v.p.y); float f=std::min(1.f,.1120f/std::max(.01f,cr-eyeY-.004f)); for(auto&v:r.m.v)if(v.x[2]==B_HEAD&&v.p.y>eyeY+.004f)v.p.y=eyeY+.004f+(v.p.y-eyeY-.004f)*f; } for(int k=0;k<6;k++)r.j[J_COUNT+k]=xfp(A[k<3?B_FAL:B_FAR],r.j[J_COUNT+k]); }
static float hitR(const LodMesh&m,V3 o,V3 d,int b0,int b1){ float best=0; auto&I=m.i[0]; for(size_t k=0;k<I.size();k+=3){ const Vtx&A=m.v[I[k]],&B=m.v[I[k+1]],&C=m.v[I[k+2]]; if(A.x[2]!=b0&&A.x[2]!=b1)continue; V3 e1=B.p-A.p,e2=C.p-A.p,p=cross(d,e2); float dt=dot(e1,p); if(fabsf(dt)<1e-12f)continue; V3 s=o-A.p; float u=dot(s,p)/dt; if(u<0||u>1)continue; V3 q=cross(s,e1); float v=dot(d,q)/dt; if(v<0||u+v>1)continue; float t=dot(e2,q)/dt; if(t>best)best=t; } return best; }
// where each palm sits on a rifle: wrist point, direction to the knuckles, palm normal (gun space: barrel along -Z)
static M4 palm(V3 wrist,V3 fingers,V3 pal){ V3 y=norm(fingers),x=norm(cross(y,pal)); return basis(x,y,cross(x,y),wrist); }
M4 gripRight(){ return palm({.036f,-.066f,.092f},{-.10f,.36f,-1.f},{-1.f,-.10f,-.05f}); }
M4 gripLeft(){ return palm({-.030f,-.042f,.070f},{.30f,.10f,-1.f},{.30f,1.f,.10f}); }
bool loadPeople(People&P,int S,const TexSink&sink){ const u8*d=nullptr; size_t n=0; 
#ifdef KESTREL_ASM
  d=k_people;n=k_people_size;
#else
  static std::vector<u8> file; for(const char*f:{"people.bin","assets/people.bin","../assets/people.bin"}){FILE*h=fopen(f,"rb");if(!h)continue;fseek(h,0,SEEK_END);file.resize(ftell(h));rewind(h);size_t g=fread(file.data(),1,file.size(),h);fclose(h);if(g==file.size())break;} d=file.data();n=file.size();
#endif
  if(n<16||memcmp(d,"PPL1",4))return false; size_t p=16; auto u=[&](size_t o){u32 x;memcpy(&x,d+o,4);return x;}; u32 nt=u(4),nm=u(8),nb=u(12); if(nm!=NFAC+NHEAD||nb!=NFAC)return false; std::vector<std::pair<const u8*,u32>> jp; for(u32 k=0;k<nt*2;k++){u32 l=u(p);p+=4;jp.push_back({d+p,l});p+=l;}
  std::vector<Raw> R(nm); float eyes[NFAC+NHEAD]={}; for(auto&r:R){ p+=16; u32 nv=u(p),nl=u(p+4);p+=8; for(auto&j:r.j){memcpy(&j,d+p,12);p+=12;} r.m.v.resize(nv);memcpy(r.m.v.data(),d+p,nv*sizeof(Vtx));p+=nv*sizeof(Vtx); for(u32 l=0;l<nl;l++){u32 c=u(p);p+=4; if(l<3){r.m.i[l].resize(c);memcpy(r.m.i[l].data(),d+p,c*4);} p+=c*4;} }
  std::atomic<int> job{0}; P.tex.resize(nt); auto pool=[&](int N,std::function<void(int)> f){ job=0; std::vector<std::thread> t; for(int k=0;k<(int)std::max(1u,std::min(8u,std::thread::hardware_concurrency()));k++)t.emplace_back([&]{for(;;){int j=job++;if(j>=N)break;f(j);}}); for(auto&x:t)x.join(); };
  pool((int)nt*2,[&](int k){ if(!jp[k].second)return; int w,h,c; u8*px=stbi_load_from_memory(jp[k].first,(int)jp[k].second,&w,&h,&c,3); if(!px)return; std::vector<u8> tmp; std::vector<u8>&o=sink?tmp:k&1?P.tex[k/2].nrm:P.tex[k/2].rgb; int f=std::max(1,w/S); int W=w/f,H=h/f; o.resize((size_t)W*H*3); for(int y=0;y<H;y++)for(int x=0;x<W;x++)for(int e=0;e<3;e++){int s=0;for(int a=0;a<f;a++)for(int b=0;b<f;b++)s+=px[((y*f+a)*w+x*f+b)*3+e];o[((size_t)y*W+x)*3+e]=(u8)(s/(f*f));} P.tex[k/2].w=W;P.tex[k/2].h=H; stbi_image_free(px); if(sink)sink(k/2,k&1,W,o); });
  pool((int)nm,[&](int k){ retarget(R[k],eyes[k]); for(auto&v:R[k].m.v)v.x[0]=(u8)(L_CHAR+v.x[0]); }); for(int k=0;k<NFAC;k++)P.body[k]=R[k].m; for(int k=0;k<NHEAD;k++)P.head[k]=R[NFAC+k].m;
  // tailoring: the scanned jackets were cut for a heavier man. Bring sleeves to the girth of a soldier in a shirt, and let the shoulders slope
  for(auto&b:P.body){ for(int s=0;s<2;s++)for(int part=0;part<2;part++){ int bone=part?B_FAL+s:B_UAL+s; V3 A=BIND[SEG[bone][0]],u=norm(BIND[SEG[bone][1]]-A); double r=0,n=0; auto rad=[&](const Vtx&v,V3&ax){V3 d=v.p-A;ax=A+u*dot(d,u);return len(v.p-ax);}; V3 ax; for(auto&v:b.v)if(v.x[2]==bone&&v.w[0]>235){r+=rad(v,ax);n++;} if(n<20)continue; float want=part?.0455f:.0540f,k=std::min(1.f,want/(float)(r/n)); for(auto&v:b.v){ float w=0; for(int e=0;e<2;e++)if(v.x[2+e]==bone)w+=v.w[e]/255.f; if(w<=0)continue; float q=rad(v,ax),f=lerp(1.f,k,w); float cap=want*1.28f; if(q*f>cap&&w>.6f)f=lerp(f,(cap+(q*f-cap)*.35f)/q,w); v.p=ax+(v.p-ax)*f; } }
    for(auto&v:b.v){ float w=0; for(int e=0;e<2;e++){int k=v.x[2+e];if(k==B_CHEST||k==B_UAL||k==B_UAR)w+=v.w[e]/255.f;} float x=fabsf(v.p.x); if(w<=0||v.p.y<1.30f||x>.30f)continue; float up=sstep(1.33f,1.42f,v.p.y)*w; v.p.y-=up*.20f*clampf(x-.075f,0,.11f); if(x>.145f)v.p.x=copysignf(lerp(x,.145f+(x-.145f)*.72f,up),v.p.x); } }
  for(auto&h:P.head)for(auto&v:h.v){ float in=0; for(int e=0;e<2;e++){int b=v.x[2+e];in+=v.w[e]/255.f*(b==B_UAL||b==B_UAR?.013f:b==B_CHEST?.005f:0);} if(v.x[2]==B_FAL||v.x[2]==B_FAR){ V3 wr=BIND[v.x[2]==B_FAL?J_WRL:J_WRR],el=BIND[v.x[2]==B_FAL?J_ELL:J_ELR]; in+=.010f*clampf((dot(v.p-wr,norm(el-wr))-.05f)/.05f,0,1); } V3 n(v.n[0],v.n[1],v.n[2]); if(in>0)v.p-=norm(n)*in; } // skin under a sleeve sits a little deeper, so it cannot poke through when the arm bends
  static const float hs[3]={.0095f,.0170f,.033f}; static std::vector<Mesh> G; G.assign(MODELS*3,Mesh()); static const int H0[MODELS]={0,1,5,7,8};
  pool(MODELS*3,[&](int k){ int m=k/3,f=GEAR_FAC[m]; const LodMesh&b=P.body[f],&hd=P.head[H0[m]]; G[k]=makeGear(m,hs[k%3],[&](V3 q,int isHead){ if(isHead==2)return V3(0,eyes[NFAC+H0[m]],0); if(isHead)return q*hitR(hd,{0,1.655f,.004f},q,B_HEAD,B_HEAD); V3 dd(q.x,0,q.z); return dd*std::max(hitR(b,{0,q.y,.008f},dd,B_CHEST,B_PELVIS),.05f); }); });
  for(int m=0;m<MODELS;m++){ LodMesh&g=P.gear[m]; for(int l=0;l<3;l++){ u32 o=(u32)g.v.size(); auto&q=G[m*3+l]; g.v.insert(g.v.end(),q.v.begin(),q.v.end()); for(u32 x:q.i)g.i[l].push_back(x+o); } }
  G=std::vector<Mesh>();
  // contact shadows between skin, cloth and kit
  pool(NFAC+NHEAD,[&](int k){ LodMesh&t=k<NFAC?P.body[k]:P.head[k-NFAC]; int f=k<NFAC?k:HEAD_FAC[k-NFAC]; Mesh all; auto put=[&](const LodMesh&m,int L){u32 o=(u32)all.v.size();all.v.insert(all.v.end(),m.v.begin(),m.v.end());for(u32 x:m.i[L])all.i.push_back(x+o);}; put(t,0); size_t own=t.v.size(); if(k<NFAC)put(P.head[k==0?1:k==1?5:7],1);else put(P.body[f],1); { LodMesh g=P.gear[f==0?0:f==1?2:3]; std::vector<u32> keep; for(size_t q=0;q<g.i[1].size();q+=3)if(g.v[g.i[1][q]].x[2]!=B_HEAD)for(int e=0;e<3;e++)keep.push_back(g.i[1][q+e]); g.i[1].swap(keep); put(g,1); } all.bakeCavity(.0085f,.085f,.85f); for(size_t v=0;v<own;v++)t.v[v].c[3]=all.v[v].c[3]; });
  // first-person arms: this man's own hands and a jungle-fatigue sleeve, expressed in a frame fixed to the palm
  for(int h=0;h<5;h++)for(int s=0;s<2;s++){ Mesh&o=s?P.armR[h]:P.armL[h]; int fa=s?B_FAR:B_FAL; const V3*K=&R[NFAC+h].j[J_COUNT+s*3]; V3 wr=BIND[s?J_WRR:J_WRL],pal=norm(cross(K[1]-wr,K[2]-wr)); if(pal.y>0)pal=-pal; V3 y=norm(K[0]-wr),x=norm(cross(y,pal)); M4 inv=rigidInv(basis(x,y,cross(x,y),wr)); for(int q=0;q<2;q++){ const LodMesh&m=q?P.body[0]:P.head[h]; std::vector<int> map(m.v.size(),-1); for(size_t k=0;k<m.i[0].size();k+=3){ bool in=true; for(int e=0;e<3;e++){int b=m.v[m.i[0][k+e]].x[2];in&=b==fa||(q&&b==(s?B_UAR:B_UAL));} if(!in)continue; for(int e=0;e<3;e++){ u32 id=m.i[0][k+e]; if(map[id]<0){ Vtx v=m.v[id]; V3 n(v.n[0],v.n[1],v.n[2]),t(v.t[0],v.t[1],v.t[2]); int8_t sg=v.t[3]; v.p=xfp(inv,v.p);packn(v.n,norm(xfd(inv,n)));packn(v.t,norm(xfd(inv,t)));v.t[3]=sg;v.x[2]=v.x[3]=0;v.w[0]=255;v.w[1]=0;v.c[3]=255; map[id]=(int)o.v.size();o.v.push_back(v);} o.i.push_back((u32)map[id]); } } } o.bakeCavity(.004f,.05f,.8f); }
  for(int h=0;h<NHEAD;h++)for(auto&v:P.head[h].v)for(int s=0;s<2;s++)if(v.x[2]==B_FAL+s){ V3 W=BIND[J_WRL+s],u=norm(W-BIND[J_ELL+s]); float d=dot(v.p-W,u); if(d>-.02f)v.p=lerp(v.p,W+(v.p-W)*.90f,sstep(-.02f,.02f,d)); } // hands
#ifdef KESTREL_ASM
  releasePages(k_people,k_people_size);
#else
  std::vector<u8>().swap(file);
#endif
  return true; }

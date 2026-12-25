#include "photo.h"
#include <SDL.h>
#include <cstdio>
#include <cstring>
#include "stb_image.h"
#ifdef KESTREL_ASM
extern "C" { extern const u8 k_world[],k_props[]; extern const u32 k_world_size,k_props_size; } // incbin'd by kestrel.asm
#endif
void releasePages(const void*p,size_t n);
Asset::Asset(const char*nm){
#ifdef KESTREL_ASM
  if(!strcmp(nm,"world.bin")){p=k_world;n=k_world_size;} else if(!strcmp(nm,"props.bin")){p=k_props;n=k_props_size;} if(p)return;
#endif
  static const std::string base=[]{ char*b=SDL_GetBasePath(); std::string s=b?b:""; SDL_free(b); return s; }(); for(const std::string&d:{base+"assets/",base+"../assets/",base,std::string("assets/"),std::string("../assets/"),std::string()})if((f=fopen((d+nm).c_str(),"rb")))return; }
Asset::~Asset(){ if(f)fclose(f); }
bool Asset::read(void*o,size_t k){ if(p){ if(k>n-at)return false; memcpy(o,p+at,k); at+=k; return true; } return f&&fread(o,1,k,f)==k; }
void Asset::seek(size_t a){ if(p)at=std::min(a,n);else if(f)fseek(f,(long)a,SEEK_SET); }
Photos::Photos(){ Asset f("world.bin"); if(!f.ok())return; char m[4]; u32 h[2]={}; if(f.read(m,4)&&!memcmp(m,"OGLW",4)&&f.read(h,8)&&h[0]==1&&h[1]<200){ u32 at=12+h[1]*20; of.assign(256,-1); for(u32 k=0;k<h[1];k++){ u32 r[5]; if(!f.read(r,20))break; if(r[0]<256)of[r[0]]=(int)rec.size(); rec.push_back({at,{r[1],r[2],r[3],r[4]}}); at+=r[1]+r[2]+r[3]+r[4]; } } }
Photos::~Photos(){ Asset f("world.bin"); if(f.p)releasePages(f.p,f.n); }
static bool decode(const std::vector<u8>&b,int ch,int S,std::vector<u8>&o){ int w,h,c; if(b.empty())return false; u8*p=stbi_load_from_memory(b.data(),(int)b.size(),&w,&h,&c,ch); if(!p)return false; bool ok=w==h&&w>=S&&w%S==0; if(ok){ int k=w/S; o.resize((size_t)S*S*ch); if(k==1)memcpy(o.data(),p,o.size()); else for(int y=0;y<S;y++)for(int x=0;x<S;x++)for(int e=0;e<ch;e++){ int s=0; for(int j=0;j<k;j++)for(int i=0;i<k;i++)s+=p[((size_t)(y*k+j)*w+x*k+i)*ch+e]; o[((size_t)y*S+x)*ch+e]=(u8)((s+k*k/2)/(k*k)); } } stbi_image_free(p); return ok; }
static bool image(Asset&f,u32 n,int ch,int S,std::vector<u8>&o){ if(!n)return false; std::vector<u8> b(n); return f.read(b.data(),n)&&decode(b,ch,S,o); }
static void weave(int S,const std::vector<u8>&c,const std::vector<u8>&b,const u8*v,const u8*a,std::vector<u8>&A,std::vector<u8>&N){ A.resize((size_t)S*S*4);N.resize(A.size()); for(size_t k=0;k<(size_t)S*S;k++){ A[k*4]=c[k*3];A[k*4+1]=c[k*3+1];A[k*4+2]=c[k*3+2];A[k*4+3]=a?a[k]:255; N[k*4]=b[k*3+2];N[k*4+1]=b[k*3+1];N[k*4+2]=v?v[k]:255;N[k*4+3]=b[k*3]; } }
bool jpegLayer(const std::array<std::vector<u8>,3>&j,int S,std::vector<u8>&A,std::vector<u8>&N){ std::vector<u8> c,b,v; if(!decode(j[0],3,S,c)||!decode(j[1],3,S,b))return false; bool h=decode(j[2],1,S,v); weave(S,c,b,h?v.data():nullptr,nullptr,A,N); return true; }
bool Photos::get(int L,int S,std::vector<u8>&A,std::vector<u8>&N)const{ if(!has(L))return false; Asset f("world.bin"); if(!f.ok())return false; const Rec&r=rec[of[L]]; std::vector<u8> c,b,v,a; u32 at=r.at; auto rd=[&](int k,int ch,std::vector<u8>&o){ f.seek(at); at+=r.n[k]; return image(f,r.n[k],ch,S,o); }; bool ok=rd(0,3,c); ok=rd(1,3,b)&&ok; bool cv=rd(2,1,v),ca=rd(3,1,a); if(!ok)return false;
  weave(S,c,b,cv?v.data():nullptr,ca?a.data():nullptr,A,N); return true; }

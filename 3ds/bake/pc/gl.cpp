#include "gl.h"
#define X(T,N) PFNGL##T##PROC k_gl##N=nullptr;
GLFNS(X)
#undef X
bool loadGL(){ bool ok=true;
#define X(T,N) k_gl##N=(PFNGL##T##PROC)SDL_GL_GetProcAddress("gl" #N); if(!k_gl##N){SDL_Log("Missing OpenGL function gl%s",#N);ok=false;}
GLFNS(X)
#undef X
 return ok; }

#include <cstdio>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#include <malloc.h>
#else
#include <unistd.h>
#endif
#ifdef __GLIBC__
#include <malloc.h>
#endif
std::map<std::string,size_t> gpuMem; size_t gpuTotal(){size_t t=0;for(auto&q:gpuMem)t+=q.second;return t;}
size_t procMem(size_t*peak){
#ifdef _WIN32
  PROCESS_MEMORY_COUNTERS c; memset(&c,0,sizeof c); typedef BOOL(WINAPI*F)(HANDLE,PROCESS_MEMORY_COUNTERS*,DWORD); static F f=(F)(void*)GetProcAddress(GetModuleHandleA("kernel32.dll"),"K32GetProcessMemoryInfo"); if(!f||!f(GetCurrentProcess(),&c,sizeof c))return 0; if(peak)*peak=c.PeakWorkingSetSize; return c.WorkingSetSize;
#else
  size_t r=0,h=0; if(FILE*f=fopen("/proc/self/status","r")){ char b[256]; while(fgets(b,256,f)){sscanf(b,"VmRSS: %zu",&r);sscanf(b,"VmHWM: %zu",&h);} fclose(f); } if(peak)*peak=h*1024; return r*1024;
#endif
}
void tuneHeap(){ // big buffers live outside the heap, so freeing one really gives it back
#ifdef __GLIBC__
  mallopt(M_MMAP_THRESHOLD,256*1024); mallopt(M_TRIM_THRESHOLD,1024*1024); mallopt(M_ARENA_MAX,2);
#endif
}
void trimHeap(){
#ifdef __GLIBC__
  malloc_trim(0);
#elif defined(_WIN32)
  _heapmin();
#endif
}
bool canBC(){ static int c=-1; if(c<0){ c=!getenv("GRASS_NOBC")&&SDL_GL_ExtensionSupported("GL_EXT_texture_compression_s3tc"); const char*r=(const char*)glGetString(GL_RENDERER); std::string g=r?r:""; bool soft=false; for(const char*n:{"llvmpipe","softpipe","SwiftShader","GDI Generic"})soft|=g.find(n)!=std::string::npos; if(soft&&!getenv("GRASS_BC"))c=0; } return c; } // without a graphics card the processor would unpack every block itself: slower than it is worth
void TexArray::begin(GLuint&tex,Bc mode,int size,int layers,const char*name){ m=mode;S=size;n=layers; if(tex)glDeleteTextures(1,&tex); glGenTextures(1,&tex); t=tex; glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D_ARRAY,t); GLenum f=m==BC_1?0x83F0:m==BC_3?0x83F3:m==BC_5?0x8DBD:GL_RGBA8; int lv=0; for(int s=S;;s/=2,lv++){ glTexImage3D(GL_TEXTURE_2D_ARRAY,lv,f,s,s,n,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr); if(s<=1)break; } glTexParameteri(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MAX_LEVEL,lv); gpuNote(name,bcChainSize(m,S)*n); }
void TexArray::put(int L,const std::vector<u8>&c){ glBindTexture(GL_TEXTURE_2D_ARRAY,t); glPixelStorei(GL_UNPACK_ALIGNMENT,1); size_t at=0; int lv=0; GLenum f=m==BC_1?0x83F0:m==BC_3?0x83F3:0x8DBD; for(int s=S;;s/=2,lv++){ if(m==BC_RAW)glTexSubImage3D(GL_TEXTURE_2D_ARRAY,lv,0,0,L,s,s,1,GL_RGBA,GL_UNSIGNED_BYTE,c.data()+at); else glCompressedTexSubImage3D(GL_TEXTURE_2D_ARRAY,lv,0,0,L,s,s,1,f,(GLsizei)bcSize(m,s),c.data()+at); at+=bcSize(m,s); if(s<=1)break; } }

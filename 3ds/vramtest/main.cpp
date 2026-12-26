// Tests video memory on a real console and says what it finds, so that nobody has to judge it by eye. Touches only its own memory.
#include <3ds.h>
#include <citro3d.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/stat.h>
static FILE*lg; static int nbad; static void say(const char*f,...){ char b[200]; va_list a; va_start(a,f); vsnprintf(b,200,f,a); va_end(a); printf("%s",b); gfxFlushBuffers(); if(lg){fputs(b,lg);fflush(lg);} }
static void res(const char*n,int bad,u32 at=0){ say(" %s %s",bad?"BAD ":"ok  ",n); if(bad){say(" (%d, %lX)",bad,at);nbad++;} say("\n"); }
static u32 pat(u32 k,u32 s){ k=k*2654435761u+s; return k^k>>13; } static void fill(u32*p,u32 n,u32 s){for(u32 k=0;k<n/4;k++)p[k]=pat(k,s);GSPGPU_FlushDataCache(p,n);} static int diff(const u32*p,u32 n,u32 s,u32&at){int b=0;for(u32 k=0;k<n/4;k++)if(p[k]!=pat(k,s)){if(!b++)at=k*4;}return b;}
static volatile const char*where="start"; static volatile u32 beat; static void dog(void*){ u32 b=~0u;int n=0; for(;;){svcSleepThread(1000000000ll); if(beat!=b){b=beat;n=0;}else if(++n==8){say("\n STOPPED at: %s\n Send a photo. Hold POWER.\n",(const char*)where);} } }
static void at(const char*w){where=w;beat++;}
static u32*back; // main memory to read things back into
static void readV(void*v,u32 n){ GSPGPU_FlushDataCache(back,n); C3D_SyncTextureCopy((u32*)v,0,back,0,n,8); svcSleepThread(20000000); GSPGPU_InvalidateDataCache(back,n); }
static void sync1(void*a,void*b,u32 n){ C3D_SyncTextureCopy((u32*)a,0,(u32*)b,0,n,8); C3D_FrameBegin(0); C3D_FrameEnd(GX_CMDLIST_FLUSH); }
// one frame that does nothing but clear and show both screens
static C3D_RenderTarget*top_,*bot_;
static void spin(int n){ for(int k=0;k<n;k++){ beat++; C3D_FrameBegin(C3D_FRAME_SYNCDRAW); C3D_RenderTargetClear(top_,C3D_CLEAR_ALL,k&1?0x203040FF:0x304020FF,0); C3D_FrameDrawOn(top_); C3D_FrameEnd(0); } }
int main(){ gfxInitDefault(); gfxSetDoubleBuffering(GFX_BOTTOM,false); consoleInit(GFX_BOTTOM,nullptr); mkdir("sdmc:/3ds",0777); lg=fopen("sdmc:/3ds/GrassLaydown-vram.txt","w"); threadCreate(dog,nullptr,8192,0x1A,-2,true);
  say(" GRASS LAYDOWN video memory test 1\n\n"); C3D_Init(0x20000); top_=C3D_RenderTargetCreate(480,400,GPU_RB_RGBA8,GPU_RB_DEPTH24_STENCIL8); C3D_RenderTargetSetOutput(top_,GFX_TOP,GFX_LEFT,GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8)|GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8)|GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_X));
  bool n3=false; APT_CheckNew3DS(&n3); say(" %s  app %lu MB  line %lu K  video %lu K\n",n3?"New":"Old",osGetMemRegionSize(MEMREGION_APPLICATION)>>20,linearSpaceFree()>>10,vramSpaceFree()>>10); const u32 M=0x100000; back=(u32*)linearAlloc(M+0x1000); u32*src=(u32*)linearAlloc(M); if(!back||!src||!top_){say(" no memory\n");for(;;)svcSleepThread(100000000);} u32 a=0; int b;
  at("drawing"); spin(30); at("small copy"); fill(src,0x4000,1); void*v=vramAlloc(0x4000); sync1(src,v,0x4000); readV(v,0x4000); b=diff(back,0x4000,1,a); res("copy 16 KB in and out",b,a);
  vramFree(v);
  static const u32 SZ[6]={0x20000,0x40010,699040,0x80000,0xAAAA0,0x100000}; for(int k=0;k<6;k++){ const u32 n=SZ[k]; at("copies"); u8*g=(u8*)vramAlloc(n+0x2000); if(!g){say(" skip %lu\n",n);continue;} fill(src,0x1000,90); sync1(src,g,0x1000); sync1(src,g+((n+0x100F)&~0xF),0xFF0); fill(src,n&~0xF,2+k); sync1(src,g+0x1000,n&~0xF); readV(g+0x1000,n&~0xF); b=diff(back,n&~0xF,2+k,a); char t[40]; snprintf(t,40,"copy %lu bytes",n); res(t,b,a); readV(g,0x1000); b=diff(back,0x1000,90,a); if(b)res("  spilled in front",b,a); readV(g+((n+0x100F)&~0xF),0xFF0); b=diff(back,0xFF0,90,a); if(b)res("  spilled behind",b,a); vramFree(g); }
  { at("early return"); int early=0; void*w=vramAlloc(M); if(w){ spin(4); for(int k=0;k<4;k++){ fill(src,M,20+k); const u64 t0=svcGetSystemTick(); C3D_SyncTextureCopy(src,0,(u32*)w,0,M,8); const u64 t1=svcGetSystemTick(); C3D_FrameBegin(0);C3D_FrameEnd(GX_CMDLIST_FLUSH); const u64 t2=svcGetSystemTick(); if(t1-t0<(t2-t0)/2)early++; if(!k)say("      1 MB: %lu us, really %lu us\n",(u32)((t1-t0)/268),(u32)((t2-t0)/268)); } say(" note the wait came back early %d of 4\n",early); vramFree(w);} }
  { at("video memory keeps"); const u32 S=0x40000; void*q[12]; int n=0; while(n<12&&(q[n]=vramAlloc(S)))n++; for(int k=0;k<n;k++){fill(src,S,40+k);sync1(src,q[k],S);} spin(150); int tot=0; u32 f=0; for(int k=0;k<n;k++){readV(q[k],S);b=diff(back,S,40+k,a);if(b&&!tot)f=(u32)q[k]+a;tot+=b;} char t[40];snprintf(t,40,"%d blocks kept for 5 s",n);res(t,tot,f);
    at("copies between frames"); tot=0; for(int k=0;k<60&&n;k++){ const int e=k%n; fill(src,S,70+k); sync1(src,q[e],S); spin(1); readV(q[e],S); b=diff(back,S,70+k,a); if(b&&!tot)f=(u32)q[e]+a; tot+=b; } res("60 copies while drawing",tot,f);
    at("the game's swaps"); tot=0; for(int k=0;k<40&&n>1;k++){ const int e=k%n; fill(src,S,140+k); sync1(src,q[e],S); vramFree(q[e]); q[e]=vramAlloc(S); if(!q[e])break; fill(src,S,200+k); sync1(src,q[e],S); spin(1); readV(q[e],S); b=diff(back,S,200+k,a); if(b&&!tot)f=(u32)q[e]+a; tot+=b; } res("free and take again",tot,f); for(int k=0;k<n;k++)if(q[k])vramFree(q[k]); }
  { at("main memory"); u32*big=nullptr; u32 n=linearSpaceFree()&~0xFFFFF; while(n&&!(big=(u32*)linearAlloc(n)))n-=0x100000; if(big){ fill(big,n,300); spin(60); GSPGPU_InvalidateDataCache(big,n); b=diff(big,n,300,a); char t[40];snprintf(t,40,"main memory %lu MB",n>>20);res(t,b,a); linearFree(big);} }
  { at("the other way (DMA)"); void*w=vramAlloc(0x80000); if(w){ fill(src,0x80000,500); gspWaitForVBlank(); GX_RequestDma(src,(u32*)w,0x80000); svcSleepThread(50000000); readV(w,0x80000); b=diff(back,0x80000,500,a); res("DMA copy",b,a); vramFree(w);} }
  { at("smoothing buffers"); C3D_RenderTargetDelete(top_); top_=C3D_RenderTargetCreate(240,400,GPU_RB_RGBA8,GPU_RB_DEPTH24_STENCIL8); if(top_){C3D_RenderTargetSetOutput(top_,GFX_TOP,GFX_LEFT,GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8)|GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8)); spin(30);} res("screen size changed",!top_); }
  { at("processor reads video memory"); void*w=vramAlloc(0x4000); if(w){fill(src,0x4000,1);sync1(src,w,0x4000);svcSleepThread(20000000);b=diff((u32*)w,0x4000,1,a);res("read by processor",b,a);vramFree(w);} }
  at("finished"); say("\n %s\n Please send a photo of this.\n START: leave\n",nbad?"SOMETHING IS WRONG (see BAD)":"ALL OK"); if(lg)fclose(lg);lg=nullptr; while(aptMainLoop()){beat++;hidScanInput();if(hidKeysDown()&KEY_START)break;gspWaitForVBlank();} C3D_Fini(); gfxExit(); return 0; }

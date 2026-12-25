// File formats shared by the baker (PC) and the game (3DS). Everything little-endian, everything 4-byte aligned.
#pragma once
#include <stdint.h>
enum{ CH_PAVN,CH_VC1,CH_VC2,CH_GI,CH_COUNT };
enum{ FR_US=4,FR_VN=3 }; // men on your side: how many different ones each set holds (the original console carries one fewer)
enum{ GN_M16,GN_M14,GN_M1D,GN_M60,GN_M2C,GN_COUNT };
// baked animation frames: the console only blends two of these, it never touches a skeleton
enum{ AF_RUN=0,AF_WALKAIM=8,AF_STAND=16,AF_STANDK=17,AF_CROUCH=18,AF_CROUCHK=19,AF_RELOAD=20,AF_FLINCH=24,AF_DEATHA=25,AF_DEATHB=32,AF_WALK=39,AF_COUNT=47 };
enum{ ATL_BAGS,ATL_CONC,ATL_PLANK,ATL_TIN,ATL_OD,ATL_BURNT,ATL_STONE,ATL_CRATE,ATL_TARP,ATL_BURLAP,ATL_THATCH,ATL_BARK,ATL_DIRT,ATL_FLAG,ATL_SIGN,ATL_PLASTER };
enum{ CUT_GRASS0,CUT_GRASS1,CUT_WHEAT,CUT_WIRE,CUT_TREE0,CUT_TREE1,CUT_SNAG,CUT_BUSH };
struct ModelHdr{ uint32_t magic,nv,frames,nlod,ni[4]; float scale; uint32_t pad[3]; };    // then: Stat[nv], Anim[nv*frames], u16 idx (lod0,lod1..)
struct VStat{ int16_t u,v; uint8_t c[4]; };                                                // uv/32767, colour
struct VAnim{ int16_t p[3],pw; int8_t n[3],pad; };                                         // position*scale, normal; 12 bytes, every byte fetched
struct VWorld{ int16_t p[3],pad; int16_t u,v; uint8_t c[4]; };                    // position/256 m, uv/32767
struct MapHdr{ uint32_t magic; float half; uint32_t nv,ni,nchunk,nter,nteri,nterc,nbox,ncard,npost,nrack,nfire,nspawn,ncrate; float sun[3],sunC[3],amb[3],fog[3],fogDen; float start[4]; float prop[4]; uint32_t nfar,nfari,ngrass,ngrassi; };
struct MChunk{ float mn[3],mx[3]; uint32_t i0,n,d0,dn,c0,cn; };                             // index ranges: solid, close-up clutter, cut-out (wire, plants)
struct MBox{ int16_t mn[3],mx[3]; uint8_t mat,fl; uint8_t pad[2]; };                        // centimetres
struct MCard{ float p[3]; float w,h; uint8_t kind,c; uint8_t pad[2]; };                     // billboard: tree, bush
struct MPt{ float p[3]; float a; int32_t k; };                                              // post / rack / fire / spawn / crate
enum{ HM_N=129, NAV_N=256 };                                                                // 1 m heights (u16, 1/256 m), half-metre nav+cover grid (u8 obstacle height, 1/16 m)
struct SndHdr{ uint32_t magic,n,rate; };                                                    // then n * {u32 offset,len(samples)}, then s16 mono

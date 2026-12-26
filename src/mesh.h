#pragma once
#include "kmath.h"
#include <vector>
#include <functional>
enum Layer:u8{ L_GRASS,L_DIRT,L_GRAVEL,L_SOIL,L_CONCRETE,L_BURLAP,L_PLANK,L_CORRUG,L_ODMETAL,L_BRICK,L_PLASTER,L_TILE,L_BARK,L_HAY,L_CAMO,L_KHAKI,L_SKIN,L_GUNMETAL,L_POLYMER,L_LAQUER,L_WEB,L_LEAF,L_PINE,L_BLADE,L_WHEAT,L_NET,L_WIRE,L_RUBBER,L_FLAG,L_MAP,L_CRATE,L_LEATHER,L_EYE,L_MITCH,L_BLACK,L_CHECK,L_BAMBOO,L_RICE,L_STENCIL,L_OLDCONC,L_STONE,L_BURNWOOD,L_BURNT,L_ASH,L_TARP,L_FLOORT,L_CROSS,L_PAINT,L_STUCCO,L_ASPHALT,L_PAVER,L_CLOTH,L_GLASS,L_HEDGE,L_SLATE,L_SHUTTER,L_SIGN,L_LAWN,L_ENAMEL,L_HAIR,L_FROND,L_BANANA,L_COUNT };
struct Vtx{ V3 p; int8_t n[4]; int8_t t[4]; float uv[2]; u8 c[4]; u8 x[4]; u8 w[4]; }; // c=tint rgb + baked AO ; x=layer,sway,bone0,bone1 ; w=weights
static_assert(L_COUNT<=64,"layers 64+ belong to the people"); static_assert(sizeof(Vtx)==40,"vertex layout");
inline void packn(int8_t*o,V3 n){o[0]=(int8_t)lrintf(clampf(n.x,-1,1)*127);o[1]=(int8_t)lrintf(clampf(n.y,-1,1)*127);o[2]=(int8_t)lrintf(clampf(n.z,-1,1)*127);o[3]=0;}
constexpr u8 L_CHAR=64; // layers from here index the photographic character textures
struct Mesh{ // builder: set xf / layer / tint and add shapes
  std::vector<Vtx> v; std::vector<u32> i; M4 xf=ident(); u8 layer=0; V3 tint{1,1,1}; float uvs=1; u8 sway=0; float round=0; int segs=1; float wear=0; bool lowSeg=false; float edge=0; /* how much this spot gets rubbed: rides along in the third weight */
  u32 vert(V3 p,V3 n,V3 t,float u,float w);
  void quad(V3 a,V3 b,V3 c,V3 d,float u0,float v0,float u1,float v1);          // a,b,c,d counter-clockwise
  void box(V3 mn,V3 mx,float tess=1e9f,int skip=0);                            // world-planar uvs, optional tessellation; skip bit0=bottom
  void cyl(V3 a,V3 b,float r0,float r1,int seg,bool caps=true);
  void extrude(const std::vector<std::pair<float,float>>& poly,float hw,float bevel=0.0f,float x0=0); // (forward,up) profile, thickness along x
  void ellip(V3 c,V3 r,int seg,int rings,float squareness=1);
  void ell_(V3 c,V3 r){ellip(c,r,16,10);} void ring(V3 c,V3 axis,float R,float r,int seg,int sides);
  void append(const Mesh&m,const M4&x); void subdivide(float maxEdge); void bakeCavity(float cell,float reach,float power=1);
};
enum{ B_PELVIS,B_CHEST,B_HEAD,B_UAL,B_UAR,B_FAL,B_FAR,B_THL,B_THR,B_SHL,B_SHR,B_FTL,B_FTR,B_COUNT };
enum{ J_PELVIS,J_CHEST,J_NECK,J_HEAD,J_SHL,J_SHR,J_ELL,J_ELR,J_WRL,J_WRR,J_HIPL,J_HIPR,J_KNL,J_KNR,J_ANL,J_ANR,J_TOL,J_TOR,J_COUNT };
extern const V3 BIND[J_COUNT];
constexpr int MODELS=5; Mesh makeGear(int model,float h,const std::function<V3(V3,int)>&fit); // 0,1 GI  2 PAVN  3,4 Viet Cong
Mesh makeM16(bool mag); Mesh makeM16Mag(); Mesh makeAK(bool rpk); Mesh makeM60(); Mesh makeM14(bool mag); Mesh makeM14Mag(); Mesh makeM1D(); Mesh makeCarbine(); Mesh makeRecoilless(); const Mesh& makeM16MagLow(); Mesh makeBazooka(bool mounted); Mesh makeLaw(); Mesh makeRocket(); Mesh makeTruck(); Mesh makeHuey(int part); Mesh makeHat(); Mesh makeHair(bool longer); Mesh makeBundle(); Mesh makeGateLeaf(); Mesh makeJeepProp(); Mesh makeTank(int type,int part,bool low); /* part 0 hull, 1 turret, 2 gun */ Mesh makeGrenade(); Mesh makeTripod();
Mesh lowGun(int kind); 
constexpr float M16_SIGHT_Y=.125f; constexpr float M16_MUZZLE=.665f;

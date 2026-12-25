#pragma once
// Things that appear many times are modelled once and stamped: a sandbag costs 32 bytes per bag, not two kilobytes.
#include "mesh.h"
enum StampKind:u8{ // the scans come first, in the order of assets/props.bin
  P_MILCRATE,P_MILOPEN,P_CHEST,P_AMMOBOX,P_DRUM,P_JERRY,P_CASE1,P_CASE2,P_RADIO,P_TYRE,P_TARPCAR,P_AIRCON,P_BASKET,P_ROCK1,P_ROCK2,P_CARTON,P_DESK,P_TABLE,P_BED,P_BUCKET,P_TRASHCAN,P_CHAIR,P_BRANCH,P_MEDBOX,P_STUMP,P_METER,P_CEMENT,P_SCANS,
  P_BAG0=P_SCANS,P_BAG1,P_BAG2,P_CUB,P_TAXI,P_SALOON,P_LEAF,P_BALCONY,P_CYCLO,P_COUNT };
struct Stamp{ V3 p; int16_t q[4]; u16 s[4]; u8 c[4]; u8 kind=0,pad[3]={}; }; // position, turn, scale/8, tint + sky visibility
struct StampGPU{ V3 p; int16_t q[4]; u16 s[4]; u8 c[4]; }; static_assert(sizeof(StampGPU)==32,"stamp");
Stamp makeStamp(int kind,const M4&place,V3 scale,V3 tint);
Mesh sculptStamp(int kind);   // the ones made by hand
struct StampLod{ int v0=0; u32 off[3]={},n[3]={}; V3 mn,mx; float r=0; int layer=0; bool scan=false; };

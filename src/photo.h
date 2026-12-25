#pragma once
// Photographed materials (assets/world.bin, built by tools/photo/materials.py from public-domain scans). Read one layer at a time; nothing stays in memory.
#include "mesh.h"
#include <vector>
#include <string>
#include <cstdio>
struct Photos{ struct Rec{u32 at,n[4];}; std::vector<Rec> rec; std::vector<int> of; Photos(); ~Photos();
  bool has(int layer)const{return layer<(int)of.size()&&of[layer]>=0;}
  bool get(int layer,int S,std::vector<u8>&albedo,std::vector<u8>&bumps)const; }; // both S*S*4; bumps in the engine's order: gloss, ny, cavity, nx
// an art file, baked into the program or lying beside it; either way it reads the same
struct Asset{ const u8*p=nullptr; size_t n=0,at=0; FILE*f=nullptr; explicit Asset(const char*name); ~Asset(); bool ok()const{return p||f;} bool read(void*o,size_t k); void seek(size_t a); Asset(const Asset&)=delete; };
#include <array>
bool jpegLayer(const std::array<std::vector<u8>,3>&jpg,int S,std::vector<u8>&albedo,std::vector<u8>&bumps);

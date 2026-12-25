#pragma once
#include "mesh.h"
// Real human bodies, faces and clothes baked by tools/bake_people.py from MakeHuman's CC0 assets, dressed in the kit from models.cpp.
constexpr int NFAC=3,NHEAD=9; constexpr int HEAD_FAC[NHEAD]={0,0,0,0,0,1,1,2,2}; constexpr int GEAR_FAC[MODELS]={0,0,1,2,2}; // heads: boone kowalski reyes washington tran | minh duc | hai nam
struct PeopleTex{ int w=0,h=0; std::vector<u8> rgb,nrm; };
struct LodMesh{ std::vector<Vtx> v; std::vector<u32> i[3]; };
struct People{ std::vector<PeopleTex> tex; LodMesh body[NFAC],head[NHEAD],gear[MODELS]; Mesh armR[5],armL[5]; };
M4 gripRight(); M4 gripLeft();
typedef std::function<void(int layer,int kind,int size,std::vector<u8>&rgb)> TexSink; // kind 0 colour, 1 bumps; called from worker threads, nothing is kept
bool loadPeople(People&p,int texSize,const TexSink&sink=nullptr);

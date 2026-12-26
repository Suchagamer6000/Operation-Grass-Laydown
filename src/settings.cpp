#include "settings.h"
#include <fstream>
#include <map>
#include <sstream>
const char* PRESETS[6]={"Potato","Low","Medium","High","Ultra","Custom"}; const char* LOOKS[4]={"War, 2008","Gritty '45","Classic Glow","Full colour"}; const char* FOGS[4]={"Thin","Dynamic weather","Heavy","Custom"}; const char* DIFFS[4]={"Recruit","Regular","Hardened","Veteran"};
void Settings::applyPreset(int p){ preset=p; if(p>4)return; const float rd[]={80,120,190,280,360},rs[]={.7f,.85f,1,1,1}; const int tx[]={128,256,512,512,512},sh[]={0,1,2,3,3},sr[]={512,1024,1024,1536,3072},gr[]={0,1,2,3,4}; renderDist=rd[p];resScale=rs[p];texSize=tx[p];shadow=sh[p];shadowRes=sr[p];grass=gr[p];trees=p>1?2:p; normalMaps=p>=2;ssao=p>=2;bloom=p>=1;fxaa=p>=2;shafts=p>=3;soft=p>=2;dof=p>=2;msaa=p==4?4:0;aniso=p<2?1:p==2?4:8;lod=p<2?0:p==2?1:2; }
#define FIELDS(X) X(preset)X(look)X(renderDist)X(fog)X(fogDensity)X(texSize)X(shadow)X(shadowRes)X(grass)X(trees)X(msaa)X(aniso)X(lod)X(resScale)X(normalMaps)X(ssao)X(bloom)X(fxaa)X(shafts)X(soft)X(dof)X(occlusion)X(vsync)X(fullscreen)X(width)X(height)X(fpsCap)X(showPerf)X(sens)X(adsSens)X(fov)X(volume)X(invertY)X(grain)X(subtitles)X(toggleAds)X(difficulty)X(campaign)
void Settings::save(const std::string&f)const{ std::ofstream o(f);
#define X(n) o<<#n<<"="<<n<<"\n";
 FIELDS(X)
#undef X
 o<<"name="<<name<<"\nlastIp="<<lastIp<<"\n"; }
void Settings::load(const std::string&f){ std::ifstream i(f); std::string l; while(std::getline(i,l)){ size_t e=l.find('='); if(e==std::string::npos)continue; std::string k=l.substr(0,e),v=l.substr(e+1); if(!v.empty()&&v.back()=='\r')v.pop_back(); if(k=="name"){name=v.substr(0,15);continue;} if(k=="lastIp"){lastIp=v;continue;} std::istringstream s(v);
#define X(n) if(k==#n){decltype(n) t=n; if(s>>t)n=t;}
 FIELDS(X)
#undef X
 }
 auto c=[](auto&x,auto a,auto b){ if(!(x>=a))x=a; if(x>b)x=b; }; c(preset,0,5);c(look,0,3);c(renderDist,60.f,420.f);c(fog,0,3);c(fogDensity,.2f,4.f);c(shadow,0,3);c(shadowRes,256,4096);c(grass,0,4);c(trees,0,2);c(msaa,0,8);c(aniso,1,16);c(lod,0,2);c(resScale,.4f,1.5f);c(width,640,7680);c(height,360,4320);c(sens,.1f,5.f);c(adsSens,.1f,2.f);c(fov,55.f,100.f);c(volume,0.f,1.f);c(difficulty,0,3);c(campaign,1,3);c(fpsCap,0,500); if(texSize!=64&&texSize!=128&&texSize!=256&&texSize!=512)texSize=256; if(name.empty())name="Recruit"; }

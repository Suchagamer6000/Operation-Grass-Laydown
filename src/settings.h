#pragma once
#include <string>
// Everything the options menu can change. Presets fill the graphics half; every knob can still be tweaked afterwards.
struct Settings{
  int preset=2;            // 0 Potato 1 Low 2 Medium 3 High 4 Ultra 5 Custom
  int look=0;              // 0 World war, 2008  1 Gritty Pacific  2 Classic bloom  3 Full colour
  float renderDist=190;    // metres
  int fog=1;               // 0 thin 1 dynamic 2 heavy 3 custom
  float fogDensity=1.f;    // multiplier
  int texSize=256,shadow=2,shadowRes=1024,grass=2,trees=2,msaa=0,aniso=4,lod=1; float resScale=1.f; bool normalMaps=true,ssao=false,bloom=true,fxaa=true,shafts=false,soft=true,dof=true,occlusion=true;
  bool vsync=true,fullscreen=false; int width=1280,height=720; int fpsCap=0; bool showPerf=false;
  float sens=1.f,adsSens=.7f,fov=70,volume=.8f; bool invertY=false,grain=true,subtitles=true,toggleAds=false; int difficulty=1; int campaign=1; std::string name="Recruit"; std::string lastIp="";
  void applyPreset(int p); void load(const std::string&); void save(const std::string&)const;
};
extern const char* PRESETS[6]; extern const char* LOOKS[4]; extern const char* FOGS[4]; extern const char* DIFFS[4];

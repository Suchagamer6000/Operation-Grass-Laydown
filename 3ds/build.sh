#!/bin/bash
# Some releases of makerom ignore the minor part of -ver (a name clash with their own version number) and mark the file 2.0; check with ctrtool.
# Builds both CIAs.  Needs devkitPro (3ds-dev), makerom and bannertool.   ./build.sh [old|new]
set -e; cd "$(dirname "$0")"; export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro} DEVKITARM=${DEVKITARM:-/opt/devkitpro/devkitARM}; T=$DEVKITPRO/tools/bin; A=$DEVKITARM/bin/arm-none-eabi-; MAKEROM=${MAKEROM:-makerom}; BANNER=${BANNERTOOL:-bannertool}; ASSETS=${ASSETS:-assets}; W=${WORK:-build}; OUT=${OUT:-.}; mkdir -p "$W" "$OUT"
for v in ${1:-old new}; do
  D=$W/$v; R=$D/romfs; mkdir -p $D/gen $R
  for s in world skin; do $T/picasso -o $D/${s}.shbin shaders/$s.v.pica; (cd $D && $T/bin2s -H gen/${s}_shbin.h $s.shbin > gen/$s.s); done
  for f in $ASSETS/$v/*.png; do n=$(basename $f .png); o=$R/$n.t3x; [ $o -nt $f ] && continue
    case $n in font) x="-f a4 -m none";; ui) x="-f rgba4";; cut|fx|city|town*) x="-f etc1a4 -q high -m triangle";; macro*) [ $v = new ] && x="-f etc1a4 -q high -m triangle" || x="-f etc1 -q high -m triangle";; sky*) x="-f etc1 -q high";; *) x="-f etc1 -q high -m triangle";; esac
    [ $n = font ] && x="-f a4"; echo "$T/tex3ds $x -z lz11 -o $o.part $f && mv $o.part $o"; done | xargs -P3 -I{} sh -c '{}'
  cp $ASSETS/$v/*.bin $ASSETS/$v/*.map $R/
  F="-O2 -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -ffast-math -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -std=gnu++17 -D__3DS__ -I$DEVKITPRO/libctru/include -I$D/gen -w"; [ $v = new ] && F="$F -DNEW3DS"; F="$F $EXTRA"
  for c in game gfx snd net main; do echo $c; done | xargs -P3 -I{} ${A}g++ $F -c source/{}.cpp -o $D/{}.o
  ${A}g++ -specs=3dsx.specs -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -Wl,--gc-sections $D/{game,gfx,snd,net,main}.o -x assembler-with-cpp $D/gen/world.s $D/gen/skin.s -x none -L$DEVKITPRO/libctru/lib -lcitro3d -lctru -lm -o $D/game.elf
  if [ $v = new ]; then N="Operation Grass Laydown (New 3DS)"; I=0xF1973; X="178MB"; C=804MHz; L=true; K=true; O=OperationGrassLaydown-New3DS; else N="Operation Grass Laydown"; I=0xF1968; X="Legacy"; C=268MHz; L=false; K=false; O=OperationGrassLaydown-3DS; fi
  $BANNER makesmdh -s "$N" -l "$N" -p "The hill at eight o'clock" -i meta/icon.png -o $D/icon.smdh >/dev/null
  $BANNER makebanner -i meta/banner.png -a meta/banner.wav -o $D/banner.bnr >/dev/null
  $MAKEROM -f cia -ver 2064 -o "$OUT/$O.cia" -elf $D/game.elf -rsf meta/app.rsf -icon $D/icon.smdh -banner $D/banner.bnr -target t -exefslogo -DAPP_TITLE="GrassLaydown" -DAPP_CODE="CTR-P-OGL${v:0:1}" -DAPP_ID=$I -DAPP_ROMFS=$R -DAPP_MODE_EXT=$X -DAPP_CPU=$C -DAPP_L2=$L -DAPP_CORE2=$K
  ls -la "$OUT/$O.cia"
done

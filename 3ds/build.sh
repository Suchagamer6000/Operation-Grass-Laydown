#!/bin/bash
# Some releases of makerom ignore the minor part of -ver (a name clash with their own version number) and mark the file 2.0; check with ctrtool.
# Builds both CIAs.  Needs devkitPro (3ds-dev), makerom and bannertool.   ./build.sh [old|new]
set -e; cd "$(dirname "$0")"; export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro} DEVKITARM=${DEVKITARM:-/opt/devkitpro/devkitARM}; T=$DEVKITPRO/tools/bin; A=$DEVKITARM/bin/arm-none-eabi-; MAKEROM=${MAKEROM:-makerom}; BANNER=${BANNERTOOL:-bannertool}; ASSETS=${ASSETS:-assets}; W=${WORK:-build}; OUT=${OUT:-.}; mkdir -p "$W" "$OUT"
pics(){ for f in $ASSETS/$1/*.png; do n=$(basename $f .png); o=$2/$n.t3x; [ $o -nt $f ] && [ $o -nt era.py ] && continue; [ $1 = old ] && q=new || q=old; if cmp -s $f $ASSETS/$q/$n.png && [ $W/$q/romfs/$n.t3x -nt $f ] && [ $W/$q/romfs/$n.t3x -nt era.py ]; then cp $W/$q/romfs/$n.t3x $o; continue; fi # both consoles share most pictures
    case $n in font) x="-f a4 -m none";; ui) x="-f rgba4";; cut|fx|city|town*|treeline|hud) x="-f etc1a4 -q high -m triangle";; macro*|j_macro*|near*|j_near*) x="-f etc1a4 -q medium -m triangle";; sky*|j_sky*) x="-f rgb565";;  *) x="-f etc1 -q high -m triangle";; esac
    [ $n = font ] && x="-f a4"; echo "python3 era.py $f $o.png && $T/tex3ds $x -z lz11 -o $o.part $o.png && mv $o.part $o && rm $o.png"; done | xargs -P4 -I{} sh -c '{}'; }
for v in ${1:-old new}; do
  D=$W/$v; R=$D/romfs; mkdir -p $D/gen $R
  for s in world skin; do $T/picasso -o $D/${s}.shbin shaders/$s.v.pica; (cd $D && $T/bin2s -H gen/${s}_shbin.h $s.shbin > gen/$s.s); done
  pics $v $R
  mkdir -p $W/maps/$v; for f in $ASSETS/$v/*.map; do m=$W/maps/$v/$(basename $f); [ $m -nt $f ] && [ $m -nt era.py ] && [ $m -nt order.py ] || { python3 era.py $f $m; python3 order.py $m; }; done
  cp $ASSETS/$v/*.bin $W/maps/$v/*.map $R/
  if [ $v = new ]; then # the New 3DS also carries the original console's art, for its fast mode, and packs both to stay small
    rm -rf $R/f; mkdir -p $W/old/romfs $R/f; pics old $W/old/romfs; for f in $W/old/romfs/*.t3x; do n=$(basename $f); cmp -s $ASSETS/old/${n%.t3x}.png $ASSETS/new/${n%.t3x}.png || cp $f $R/f/; done
    P=$D/pack; mkdir -p $P/f; mkdir -p $W/maps/old; for f in $ASSETS/old/*.map; do m=$W/maps/old/$(basename $f); [ $m -nt $f ] && [ $m -nt era.py ] && [ $m -nt order.py ] || { python3 era.py $f $m; python3 order.py $m; }; done; for f in $ASSETS/new/*.bin $W/maps/new/*.map $ASSETS/old/*.bin $W/maps/old/*.map; do n=$(basename $f); case $f in $ASSETS/old/*|$W/maps/old/*) q=$ASSETS/new/$n; case $n in *.map) q=$W/maps/new/$n;; esac; cmp -s $f $q && { rm -f $P/f/$n.z; continue; }; o=f/$n;; *) o=$n;; esac; [ $P/$o.z -nt $f ] || echo "python3 pack.py $f $P/$o.part && mv $P/$o.part $P/$o.z"; done | xargs -P4 -I{} sh -c '{}'; rm -f $R/*.bin $R/*.map; cp $P/*.z $R/; cp $P/f/*.z $R/f/
  fi
  F="-O2 -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -ffast-math -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -std=gnu++17 -D__3DS__ -I$DEVKITPRO/libctru/include -I$D/gen -w"; [ $v = new ] && F="$F -DNEW3DS"; F="$F $EXTRA"
  for c in game gfx snd net cpp main; do echo $c; done | xargs -P3 -I{} ${A}g++ $F -c source/{}.cpp -o $D/{}.o
  ${A}g++ -specs=3dsx.specs -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -Wl,--gc-sections $D/{game,gfx,snd,net,cpp,main}.o -x assembler-with-cpp $D/gen/world.s $D/gen/skin.s -x none -L$DEVKITPRO/libctru/lib -lcitro3d -lctru -lm -o $D/game.elf
  if [ $v = new ]; then N="Operation Grass Laydown (New 3DS)"; I=0xF1973; X="178MB"; C=804MHz; L=true; K=true; O=OperationGrassLaydown-New3DS; V=3072; else N="Operation Grass Laydown"; I=0xF1968; X="Legacy"; C=268MHz; L=false; K=false; O=OperationGrassLaydown-3DS; V=3088; fi
  $BANNER makesmdh -s "$N" -l "$N" -p "The hill at eight o'clock" -i meta/icon.png -o $D/icon.smdh >/dev/null
  $BANNER makebanner -i meta/banner.png -a meta/banner.wav -o $D/banner.bnr >/dev/null
  $MAKEROM -f cia -ver $V -o "$OUT/$O.cia" -elf $D/game.elf -rsf meta/app.rsf -icon $D/icon.smdh -banner $D/banner.bnr -target t -exefslogo -DAPP_TITLE="GrassLaydown" -DAPP_CODE="CTR-P-OGL${v:0:1}" -DAPP_ID=$I -DAPP_ROMFS=$R -DAPP_MODE_EXT=$X -DAPP_CPU=$C -DAPP_L2=$L -DAPP_CORE2=$K
  ls -la "$OUT/$O.cia"
done

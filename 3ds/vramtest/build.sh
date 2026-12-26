#!/bin/bash
# the video memory test, as a small program of its own
set -e; cd "$(dirname "$0")"; export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}; A=${DEVKITARM:-/opt/devkitpro/devkitARM}/bin/arm-none-eabi-; W=${WORK:-build}; mkdir -p $W/rom; echo test > $W/rom/x.txt; F="-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft"
${A}g++ $F -O2 -w -std=gnu++17 -fno-exceptions -fno-rtti -D__3DS__ -I$DEVKITPRO/libctru/include -c main.cpp -o $W/m.o; ${A}g++ -specs=3dsx.specs $F $W/m.o -L$DEVKITPRO/libctru/lib -lcitro3d -lctru -lm -o $W/t.elf
${BANNERTOOL:-bannertool} makesmdh -s "Grass Laydown video test" -l "Grass Laydown video test" -p "test" -i ../meta/icon.png -o $W/i.smdh >/dev/null; ${BANNERTOOL:-bannertool} makebanner -i ../meta/banner.png -a ../meta/banner.wav -o $W/b.bnr >/dev/null
${MAKEROM:-makerom} -f cia -ver 1024 -o "${OUT:-.}/GrassLaydown-VideoTest.cia" -elf $W/t.elf -rsf ../meta/app.rsf -icon $W/i.smdh -banner $W/b.bnr -target t -exefslogo -DAPP_TITLE="GrassVTest" -DAPP_CODE="CTR-P-OGLT" -DAPP_ID=0xF1975 -DAPP_ROMFS=$W/rom -DAPP_MODE_EXT=Legacy -DAPP_CPU=268MHz -DAPP_L2=false -DAPP_CORE2=false

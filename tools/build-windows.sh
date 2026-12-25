#!/bin/bash
# Cross-compiles a single self-contained grass-laydown.exe from Linux.
# needs: nasm, g++-mingw-w64-x86-64-posix, and SDL2-devel-*-mingw unpacked at $1
set -e
SDL=${1:?path to SDL2-x.y.z/x86_64-w64-mingw32}; cd "$(dirname "$0")/.."; O=build-win; mkdir -p $O
nasm -f win64 -Iassets/ src/kestrel.asm -o $O/kestrel.obj
for f in src/*.cpp src/meshopt/*.cpp; do echo "$f"; done | xargs -P"$(nproc)" -I{} sh -c 'x86_64-w64-mingw32-g++-posix -std=c++17 -O2 -DKESTREL_ASM -I'"$SDL"'/include/SDL2 -c {} -o '$O'/$(basename {} .cpp).o'
cat > $O/version.rc <<'RC'
1 VERSIONINFO
FILEVERSION 2,0,2,0
PRODUCTVERSION 2,0,2,0
BEGIN
 BLOCK "StringFileInfo" BEGIN BLOCK "040904b0" BEGIN
  VALUE "FileDescription","Operation Grass Laydown"
  VALUE "ProductName","Operation Grass Laydown"
  VALUE "FileVersion","2.0 revision 2"
  VALUE "ProductVersion","2.0 revision 2"
 END END
 BLOCK "VarFileInfo" BEGIN VALUE "Translation",0x409,1200 END
END
RC
x86_64-w64-mingw32-windres $O/version.rc -O coff -o $O/version.o
x86_64-w64-mingw32-g++-posix -s -static -mwindows $O/*.o $O/kestrel.obj -L"$SDL/lib" -lSDL2 -lopengl32 -lws2_32 -liphlpapi -lm -ldinput8 -ldxguid -ldxerr8 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -luuid -o $O/grass-laydown.exe
ls -la $O/grass-laydown.exe

# LIBS must hold unpacked copies of github.com/zeux/meshoptimizer and github.com/jpcy/xatlas
# a frozen copy of the PC sources the consoles' art was baked from, so changes on PC never alter the 3DS game
SRC=pc
LIBS?=libs
CXXF=-std=c++17 -O2 -DKESTREL_ASM -I$(LIBS)/meshoptimizer/src -I$(LIBS)/xatlas/source/xatlas $(shell sdl2-config --cflags) -w
PC=mesh models people pose world kestrel gl audio asm_ref sim tanks campaign looks
O=obj
all: $(O)/bake
$(O)/%.o: %.cpp core.h ../source/format.h
	@mkdir -p $(O); g++ $(CXXF) -c $< -o $@
$(O)/pc_%.o: $(SRC)/%.cpp
	@mkdir -p $(O); g++ $(CXXF) -c $< -o $@
$(O)/pc_kestrel.o: $(SRC)/kestrel.asm
	@mkdir -p $(O); cd ../.. && nasm -f elf64 -Iassets/ -o 3ds/bake/$(O)/pc_kestrel.o 3ds/bake/pc/kestrel.asm
$(O)/ext_%.o: $(LIBS)/meshoptimizer/src/%.cpp
	@mkdir -p $(O); g++ -O2 -c $< -o $@
$(O)/ext_xatlas.o: $(LIBS)/xatlas/source/xatlas/xatlas.cpp
	@mkdir -p $(O); g++ -O2 -c $< -o $@
$(O)/bake: $(O)/bake.o $(O)/core.o $(O)/maps.o $(PC:%=$(O)/pc_%.o) $(O)/ext_simplifier.o $(O)/ext_allocator.o $(O)/ext_xatlas.o
	g++ $^ -o $@ $(shell sdl2-config --libs) -lGL -lz -lpthread
.PRECIOUS: $(O)/%.o
$(O)/maps.o: hud.inc saigon.inc

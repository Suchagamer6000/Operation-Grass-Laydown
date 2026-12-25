#pragma once
// Who a man is, beyond his uniform: hair, beard, what is on his head and what is in his mouth.
#include "people.h"
enum Hair:u8{ H_CREW,H_PART,H_FADE,H_NATURAL,H_FRINGE,H_THIN,H_COUNT,H_NONE=255 }; // regulation: nothing over the ears or the collar
enum Beard:u8{ F_TACHE,F_LIGHT,F_GOATEE,F_COUNT,F_NONE=255 }; // a trimmed moustache, a light beard, a goatee
enum Hat:u8{ HAT_OWN,HAT_NONE,HAT_BOONIE,HAT_POT,HAT_POT2 };
enum Bits:u8{ BIT_BAND=1,BIT_SPECS=2,BIT_SMOKE=4,BIT_DRESS=8,BIT_TAGS=16,BIT_TOWEL=32 }; constexpr int NBITS=6;
struct Look{ u8 head,gear,hat,hair,face,bits; u8 hc; float stub,sx,sy; V3 skin{1,1,1}; }; // hc: hair colour, sx/sy: breadth and height
extern const V3 HAIR_C[8];
Look lookFor(int kind,u32 who); // kind 0 American, 1 ARVN, 2 PAVN, 3 Viet Cong, 4 civilian
Mesh growHair(const LodMesh&head,int style); Mesh growBeard(const LodMesh&head,int style); Mesh makeBit(int bit);

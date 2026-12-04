#ifndef POKEHEARTGOLD_OVY_96_H
#define POKEHEARTGOLD_OVY_96_H

#include "overlay_manager.h"


BOOL PokeathlonCourse_Init(OverlayManager *man, int *state);
BOOL PokeathlonCourse_Main(OverlayManager *man, int *state);
BOOL PokeathlonCourse_Exit(OverlayManager *man, int *state);


typedef struct {
    u16 key;
    u16 unk_02;
    u32 w[7];
} UnkStruct_ov96_021E7C04;

typedef struct {
    UnkStruct_ov96_021E7C04 e[5];
} UnkStruct_ov96_021E7C04_List;

// Inserts the entry at param1 into the 5-row ranking table at param2, bubbling it up by rank.
void ov96_021E7C04(u32 param0, UnkStruct_ov96_021E7C04 *param1, UnkStruct_ov96_021E7C04_List *param2);

#endif // POKEHEARTGOLD_OVY_96_H

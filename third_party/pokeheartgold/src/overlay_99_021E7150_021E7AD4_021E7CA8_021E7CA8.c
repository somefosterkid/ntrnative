#include "global.h"

#include "unk_02019BA4.h"
#include "overlay_99.h"
#include "overlay_99_pokeathlon_medals.h"

s32 ov99_021E7C58(void *, s32);

void ov99_021E7CA8(PokeathlonMedals *arg0, s32 arg1);

void ov99_021E7CA8(PokeathlonMedals *arg0, s32 arg1) {
    GridInputHandler_SetNextInput(arg0->grid, (u8)arg1);
    ov99_021E7C58(arg0, arg1);
}

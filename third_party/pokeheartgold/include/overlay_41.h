#ifndef POKEHEARTGOLD_OVY_41_H
#define POKEHEARTGOLD_OVY_41_H

#include "fashion_case.h"
#include "overlay_manager.h"
#include "pokepic.h"

typedef struct FashionAppData {
    SaveFashionData *saveFashionData;
    int unk_4;
    int unk_8;
} FashionAppData;

BOOL AccessoryPortrait_Init(OverlayManager *man, int *state);
BOOL AccessoryPortrait_Main(OverlayManager *man, int *state);
BOOL AccessoryPortrait_Exit(OverlayManager *man, int *state);

BOOL ov41_02246DE0(OverlayManager *man, int *state);
BOOL ov41_02246F08(OverlayManager *man, int *state);
BOOL ov41_02247150(OverlayManager *man, int *state);

struct UnkStruct_ov22_02259C58;
struct UnkStruct_ov22_02259D2C;
void ov41_0224A5D4(struct UnkStruct_ov22_02259D2C *buttons, int index, void (*func)(struct UnkStruct_ov22_02259C58 *button, void *data), void *data, int param);
struct UnkStruct_ov22_02257964;
int ov41_022482B4(struct UnkStruct_ov22_02257964 *);
void ov41_022495F0(void *param0, PokepicManager *param1, Pokemon *param2, PokepicTemplate *param3, enum HeapID heapID);

#endif // POKEHEARTGOLD_OVY_41_H

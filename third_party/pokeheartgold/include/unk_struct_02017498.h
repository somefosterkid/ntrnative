#ifndef POKEHEARTGOLD_UNK_STRUCT_02017498_H
#define POKEHEARTGOLD_UNK_STRUCT_02017498_H

#include <dwc.h>

#include "global.h"
#include "overlay_manager.h"
#include "unk_struct_0203E6C0.h"

// DS size 0x80 (OverlayManager_CreateAndGetData in sub_020192D0)
typedef struct UnkStruct_02017498 {
    UnkStruct_0203E6C0 *unk_00;
    BOOL unk_10;
    OverlayManager *appMan;
    void *unk_18;
    NNSFndHeapHandle unk_1C;
    DWCInetControl unk_20;
    int unk_88;
    BOOL unk_8C;
} UnkStruct_02017498;

#endif // POKEHEARTGOLD_UNK_STRUCT_02017498_H

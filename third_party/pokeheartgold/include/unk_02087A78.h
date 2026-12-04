#ifndef POKEHEARTGOLD_UNK_02087A78_H
#define POKEHEARTGOLD_UNK_02087A78_H

#include "overlay_40_unk_struct_0208_c06_c.h"
#include "overlay_manager.h"
#include "save.h"

struct FieldSystem;

typedef struct UnkStruct_sub_02087A8C_OverlayManager_CreateAndGetData {
    u8 unk_0[0xC];
    SaveData *unk_C;
    u8 unk_10[0x4];
    UnkStruct_0208C06C *unk_14;
    struct UnkStruct_0208BA84 unk_18;
    struct FieldSystem *unk_28;
} UnkStruct_sub_02087A8C_OverlayManager_CreateAndGetData;

extern const OverlayManagerTemplate _02102830;

#endif // POKEHEARTGOLD_UNK_02087A78_H

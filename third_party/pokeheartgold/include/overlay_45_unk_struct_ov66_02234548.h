#ifndef POKEHEARTGOLD_OVERLAY_45_UNK_STRUCT_OV66_02234548_H
#define POKEHEARTGOLD_OVERLAY_45_UNK_STRUCT_OV66_02234548_H

#include "global.h"

#include "billboard.h"
#include "field/overlay_01_021FB878.h"
#include "gf_3d_loader.h"
#include "overlay_45_unk_struct_ov66_02234798.h"

typedef struct {
    u16 unk_00;
    u16 unk_02_0 : 15;
    u16 unk_02_15 : 1;
} UnkStruct_ov66_02258B38;

typedef struct {
    Field3dModel unk_00;
    u32 unk_10;
} UnkStruct_ov66_02234958;

// Wi-Fi Plaza billboard actor pool and its resources (sizeof == 0x30 on the DS).
typedef struct UnkStruct_ov66_02234548_t {
    GF_2DGfxRawResMan *unk_00;
    GF_2DGfxRawResMan *unk_04;
    GF_3DGfxRawResMan *unk_08;
    BillboardList *unk_0C;
    UnkStruct_ov66_02234798 *unk_10;
    u32 unk_14;
    UnkStruct_ov66_02234958 unk_18;
    int unk_2C;
} UnkStruct_ov66_02234548;

#endif // POKEHEARTGOLD_OVERLAY_45_UNK_STRUCT_OV66_02234548_H

#ifndef POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_02260BE4_H
#define POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_02260BE4_H

// UnkStruct_ov115_02260BE4: the ov91 minigame's 0x38 timer/state object (ov91_0225CCC4), plus the shared
// player-info block it points at (UnkStruct_ov115_02262F50, the app's unk_48).

#include "global.h"

struct PlayerProfile;

typedef struct UnkStruct_ov115_02262DC4 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
} UnkStruct_ov115_02262DC4;

typedef struct UnkStruct_ov115_02262F50 {
    u32 unk_00;
    UnkStruct_ov115_02262DC4 *unk_04;
    const struct PlayerProfile *unk_08[4];
    u32 unk_18[4];
} UnkStruct_ov115_02262F50;

typedef struct UnkStruct_ov115_02265AD4 {
    u32 unk_00[4];
} UnkStruct_ov115_02265AD4;

typedef struct UnkStruct_ov115_02260BE4_t {
    s32 unk_00;
    BOOL unk_04;
    u32 unk_08;
    UnkStruct_ov115_02265AD4 unk_0C;
    u32 unk_1C;
    u32 unk_20[4];
    const UnkStruct_ov115_02262F50 *unk_30;
    u16 unk_34;
    u8 unk_36;
    u8 unk_37;
} UnkStruct_ov115_02260BE4;

// sizeof(UnkStruct_ov115_02260BE4) == 0x38 on the DS

#endif // POKEHEARTGOLD_OVERLAY_91_UNK_STRUCT_OV115_02260BE4_H

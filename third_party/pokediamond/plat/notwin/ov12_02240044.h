/* o12d: D/P layout of the contestant slide task of the acting step (Platinum UnkStruct_ov17_0224E1F4 / _0224B09C) */
#ifndef DP_NOTWIN_OV12_02240044_H
#define DP_NOTWIN_OV12_02240044_H

#include <nitro.h>

struct Pokemon;
struct PokemonSprite;

typedef struct UnkStruct_ov12_02240044_1 {
    void *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_ov12_02240044_1;

typedef struct UnkStruct_ov12_02240044 {
    struct Pokemon *mon;
    struct PokemonSprite *unk_04;
    UnkStruct_ov12_02240044_1 *unk_08;
    u8 contestantID;
    u8 unk_0D;
    u16 unk_0E;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    s32 unk_24;
    u16 unk_28;
    u8 unk_2A;
    u8 unk_2B;
} UnkStruct_ov12_02240044;

#endif

#ifndef POKEHEARTGOLD_OVERLAY_74_MYSTERY_GIFT_LINK_H
#define POKEHEARTGOLD_OVERLAY_74_MYSTERY_GIFT_LINK_H

#include "mystery_gift.h"
#include "player_data.h"
#include "sys_task.h"
#include "overlay_74_mystery_gift_app_data.h"

typedef void (*UnkFuncPtr_ov97_0222D0A4)(void);

// The Mystery Gift link work ov74_0223D0A4 (ov74_02229B68 allocates it, sizeof 0x3D4 on the DS)
typedef struct {
    MysteryGiftAppData *unk_00;
    MATHRandContext32 unk_04;
    SysTask *unk_1C;
    UnkFuncPtr_ov97_0222D0A4 unk_20;
    u16 unk_24;
    u8 unk_26;
    u8 unk_27;
    PlayerProfile *unk_28[16];
    WonderCard unk_68;
    u8 unk_3C0;
    u8 unk_3C1[16];
} UnkStruct_ov97_0223F1A4;

#endif // POKEHEARTGOLD_OVERLAY_74_MYSTERY_GIFT_LINK_H

#ifndef POKEHEARTGOLD_OVERLAY_74_MAIN_MENU_DATA_H
#define POKEHEARTGOLD_OVERLAY_74_MAIN_MENU_DATA_H

#include "global.h"

#include "overlay_74_unk_struct_ov97_0223f434.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "yes_no_prompt.h"
#include "player_data.h"
#include "bg_window.h"

typedef struct UnkStruct_ov74_02233230_OverlayManager_CreateAndGetData {
    u8 unk_0[0x10];
    SaveData *unk_10;
    PlayerProfile *unk_14;
    Options *unk_18;
    u32 unk_1C;
    BgConfig *unk_20;
    u8 unk_24[0xE868];
    YesNoPrompt *unk_E88C;
    u8 unk_E890[0xC];
    UnkStruct_ov97_0223F434 unk_E89C[30];
    u8 unk_12604[4];
    String *unk_12608;
    String *unk_1260C;
} UnkStruct_ov74_02233230_OverlayManager_CreateAndGetData;

#endif // POKEHEARTGOLD_OVERLAY_74_MAIN_MENU_DATA_H

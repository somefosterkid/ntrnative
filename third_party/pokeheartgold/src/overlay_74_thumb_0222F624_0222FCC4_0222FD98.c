#include "global.h"

#include "mystery_gift.h"
#include "overlay_74_mystery_gift_app_data.h"
#include "save.h"
#include "save_arrays.h"

s32 ov74_0222FD98(SaveData *saveData, MysteryGiftEventData *param1);

s32 ov74_0222FD98(SaveData *saveData, MysteryGiftEventData *param1) {
    MysteryGiftSave *mg;
    BOOL BVar1;
    u32 index;
    u32 uVar2;

    mg = Save_MysteryGift_Get(saveData);
    uVar2 = (param1->header).version;
    if ((uVar2 == 0xffffffff) && ((param1->header).id == 0xffff)) {
        Save_MysteryGift_Init(mg);
        Save_NowWriteFile_AfterMGInit(saveData, 0);
        OS_ResetSystem(0);
    }
    index = (u32)(param1->header).id;
    if ((index >= 0x64) && (index <= 0x98)) {
        uVar2 = uVar2 | 0x1180;
    }
    if (uVar2 == 0) {
        uVar2 = 0xffffffff;
    }
    if ((uVar2 & (1 << GAME_VERSION)) == 0) {
        return 1;
    }
    if (((param1->header).unique == 1) && (BVar1 = SaveMysteryGift_ReceivedFlagTest(mg, index), BVar1 == 1)) {
        return 2;
    }
    if (((param1->header).unk8E_2 == 1) && (BVar1 = SaveMysteryGift_CardFindAvailable(mg), BVar1 == 0)) {
        return 4;
    }
    BVar1 = SaveMysteryGift_FindAvailable(mg);
    if (BVar1 == 0) {
        return 3;
    }
    if ((param1->header).unk8E_5 == 1) {
        return 5;
    }
    return 0;
}

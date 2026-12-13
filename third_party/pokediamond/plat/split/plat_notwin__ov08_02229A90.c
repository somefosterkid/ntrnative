/* ov08_02229A90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov08_02229A90.h"
#include "battle_anim/battle_anim_helpers.h"
#include "sprite_system.h"

#include "../notwin/ov08_02229A90.h"

void ov08_02229A90(UnkStruct_ov08_02229D00 *arg0)
{
    ManagedSprite_GetPositionXY(arg0->unk_30, &arg0->unk_B8, &arg0->unk_BA);

    switch (arg0->unk_90) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        ManagedSprite_GetPositionXY(arg0->unk_30, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0;
        break;
    case 6:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x30;
        arg0->unk_BE += 0x20;
        break;
    case 7:
        ManagedSprite_GetPositionXY(arg0->unk_30, &arg0->unk_B8, &arg0->unk_BA);
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 4, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x30;
        arg0->unk_BE += 0x20;
        break;
    case 8:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 2, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x30;
        arg0->unk_BE += 0x20;
        break;
    case 9:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 1, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x30;
        arg0->unk_BE += 0x20;
        break;
    case 10:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 3, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x30;
        arg0->unk_BE += 0x20;
        break;
    case 11:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 5, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x30;
        arg0->unk_BE += 0x20;
        break;
    case 12:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 1, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x10;
        arg0->unk_BE += 0x10;
        arg0->unk_C0 = 0xC;
        return;
    case 13:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 1, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x20;
        arg0->unk_BC -= 0x14;
        arg0->unk_BE += 0x26;
        arg0->unk_C0 = 0x10;
        return;
    case 14:
        arg0->unk_BC = 0x80;
        arg0->unk_BE = 0x40;
        arg0->unk_C8 = 0x20;
        arg0->unk_BE += 0x20;
        break;
    case 15:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 1, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x40;
        arg0->unk_BE += 8;
        arg0->unk_C0 = 0x10;
        return;
    case 16:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 3, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x40;
        arg0->unk_BE += 8;
        arg0->unk_C0 = 0x10;
        return;
    case 17:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 5, &arg0->unk_BC, &arg0->unk_BE);
        arg0->unk_C8 = 0x40;
        arg0->unk_BE += 8;
        arg0->unk_C0 = 0x10;
        return;
    }

    arg0->unk_C0 = 0x14;
}

/* ov08_02229D00: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov08_02229A90.h"

s32 BattleAnimUtil_GetBattlerTypeDefaultPos2(s32, s32, s16 *, s16 *);

void ov08_02229D00(UnkStruct_ov08_02229D00 *arg0, s16 *arg1, s16 *arg2) {
    u32 temp_r0;

    temp_r0 = arg0->unk_90;
    switch (temp_r0) {                              /* irregular */
    case 0:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, arg1, arg2);
        *arg2 += 0x20;
        return;
    case 1:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 1, arg1, arg2);
        *arg2 += 0x26;
        return;
    case 2:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 2, arg1, arg2);
        *arg2 += 0x20;
        return;
    case 4:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 4, arg1, arg2);
        *arg2 += 0x20;
        return;
    case 3:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 3, arg1, arg2);
        *arg2 += 0x26;
        return;
    case 5:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(1, 5, arg1, arg2);
        *arg2 += 0x26;
        return;
    case 6:
        *arg1 = 0xA;
        *arg2 = 0x64;
        return;
    case 7:
        *arg1 = 0xA;
        *arg2 = 0x64;
        return;
    case 8:
        *arg1 = 0xA;
        *arg2 = 0x64;
        return;
    case 9:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, arg1, arg2);
        return;
    case 10:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, arg1, arg2);
        return;
    case 11:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, arg1, arg2);
        return;
    case 12:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, arg1, arg2);
        return;
    case 13:
        BattleAnimUtil_GetBattlerTypeDefaultPos2(0, 0, arg1, arg2);
        return;
    case 14:
        *arg1 = 0xE6;
        *arg2 = 0x20;
        return;
    case 15:
    case 16:
    case 17:
        *arg1 = -0x1E;
        *arg2 = 0xA0;
        return;
    }
}

/* BtlCmd_PayPrizeMoney: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "trainer_info.h"

#include "../notwin/ov11_02234CFC.h"

u32 BattleScript_CalcPrizeMoney(void *, void *, s32);
u32 BattleSystem_CalcMoneyPenalty(s32, s32);
TrainerInfo *BattleSystem_GetTrainerInfo(void *, s32);
s32 ov11_0223A424(void *, s32);

s32 BtlCmd_PayPrizeMoney(UnkStruct_BtlCmd_PayPrizeMoney *arg0, UnkStruct_BtlCmd_PayPrizeMoney_1 *arg1) {
    s32 temp_r1;
    u32 var_r4;

    ov11_0223A424(arg1, 1);
    if (arg0->unk_241C == 1) {
        var_r4 = BattleScript_CalcPrizeMoney(arg0, arg1, 1);
        temp_r1 = arg0->unk_2C;
        if ((0x10 & temp_r1) || (temp_r1 == 0x4B)) {
            var_r4 += BattleScript_CalcPrizeMoney(arg0, arg1, 3);
        }
        TrainerInfo_GiveMoney(BattleSystem_GetTrainerInfo(arg0, 0), var_r4);
    } else {
        var_r4 = BattleSystem_CalcMoneyPenalty(arg0->unk_68, arg0->unk_48);
        TrainerInfo_TakeMoney(BattleSystem_GetTrainerInfo(arg0, 0), var_r4);
    }
    if (var_r4 != 0) {
        arg1->unk_130 = var_r4;
    } else {
        arg1->unk_130 = 0U;
    }
    return 0;
}

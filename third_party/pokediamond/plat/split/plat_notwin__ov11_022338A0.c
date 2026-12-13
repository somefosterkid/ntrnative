/* BtlCmd_CalcCrit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "struct_decls/battle_system.h"

#include "../notwin/ov11_0223380C.h"

u32 BattleSystem_GetBattleType(BattleSystem *battleSys);
u32 BattleSystem_GetBattleStatusMask(BattleSystem *battleSys);
int BattleContext_Get(BattleSystem *battleSys, UnkStruct_ov11_022338A0 *battleCtx, int paramID, int battler);
s32 ov11_0223A424(void *, s32);
s32 ov11_0224BF3C(void *, s32, s32, s32, s32);

s32 BtlCmd_CalcCrit(BattleSystem *battleSys, UnkStruct_ov11_022338A0 *arg1) {
    ov11_0223A424(arg1, 1);
    if ((BattleSystem_GetBattleType(battleSys) & 0x400) || (BattleSystem_GetBattleStatusMask(battleSys) & 1)) {
        arg1->unk_2150 = 1;
    } else {
        arg1->unk_2150 = ov11_0224BF3C(arg1, arg1->unk_64, arg1->unk_6C, arg1->unk_214C, BattleContext_Get(battleSys, arg1, 0, arg1->unk_6C));
    }
    return 0;
}

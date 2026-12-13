/* ScrCmd_Unk01E1: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_tower_trainers.h"
#include "communication_system.h"
#include "field/field_system_decl.h"
#include "field_script_context.h"
#include "nitro/mi/memory.h"
#include "script_manager.h"
#include "struct_defs/battle_tower.h"
#include "unk_020363E8.h"

s32 ScrCmd_Unk01E1(ScriptContext *arg0) {
    BattleTower *temp_r6;
    FieldSystem *temp_r1;
    u16 temp_r4;
    u16 temp_r7;

    temp_r4 = FieldSystem_TryGetVar(arg0->fieldSystem, ScriptContext_ReadHalfWord(arg0));
    temp_r7 = FieldSystem_TryGetVar(arg0->fieldSystem, ScriptContext_ReadHalfWord(arg0));
    temp_r6 = arg0->fieldSystem->battleTower;
    MI_CpuFill8(temp_r6->commBuffer, 0U, 0x46U);
    switch (temp_r4) {                              /* irregular */
    case 0:
        temp_r1 = arg0->fieldSystem;
        BattleTower_SendPlayerData(temp_r1->battleTower, temp_r1->saveData);
        break;
    case 1:
        BattleTower_SendTrainers(arg0->fieldSystem->battleTower);
        break;
    case 2:
        BattleTower_SendShouldRetire(arg0->fieldSystem->battleTower, (s32) temp_r7);
        break;
    }
    sub_02036614((s32) CommSys_CurNetId(), temp_r6->commPayload);
    return 0;
}

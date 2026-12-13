/* ScrCmd_Unk0299: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_tower_save.h"
#include "field_script_context.h"
#include "savedata.h"
#include "script_manager.h"

s32 ScrCmd_Unk0299(ScriptContext *arg0) {
    SaveData *temp_r4;
    u16 temp_r5;

    temp_r4 = arg0->fieldSystem->saveData;
    temp_r5 = FieldSystem_TryGetVar(arg0->fieldSystem, ScriptContext_ReadHalfWord(arg0));
    WifiBattleTowerRecord_UpdateBattlePoints(SaveData_GetWifiBattleTowerRecord(temp_r4), temp_r5, 6);
    return 0;
}

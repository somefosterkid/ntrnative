/* ScrCmd_Unk01E2: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_script_context.h"
#include "script_manager.h"
#include "unk_0206B9D8.h"

s32 ScrCmd_Unk01E2(ScriptContext *arg0) {
    u16 temp_r4;

    temp_r4 = FieldSystem_TryGetVar(arg0->fieldSystem, ScriptContext_ReadHalfWord(arg0));
    sub_0206BD88(arg0->fieldSystem->task, temp_r4, ScriptContext_ReadHalfWord(arg0));
    return 1;
}

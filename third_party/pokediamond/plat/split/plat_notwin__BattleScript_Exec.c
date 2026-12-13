/* BattleScript_Exec: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "struct_defs/battle_system.h"

extern BOOL (*const ov11_0225DDE4[])(BattleSystem *battleSys, BattleContext *battleCtx);

BOOL BattleScript_Exec(BattleSystem *battleSys, BattleContext *battleCtx)
{
    return ov11_0225DDE4[battleCtx->battleScript[battleCtx->scriptCursor]](battleSys, battleCtx);
}

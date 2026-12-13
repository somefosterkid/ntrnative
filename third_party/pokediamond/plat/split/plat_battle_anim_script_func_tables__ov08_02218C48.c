#include "battle_anim/script_func_tables.h"

#include <nitro.h>

#include "battle_anim/script_func_examples.h"
#include "battle_anim/script_func_mimic.h"
#include "battle_anim/script_func_tables.h"
#include "battle_anim/script_funcs_0.h"
#include "battle_anim/script_funcs_1.h"
#include "battle_anim/script_funcs_2.h"
#include "battle_anim/script_funcs_3.h"
#include "battle_anim/script_funcs_4.h"
#include "battle_anim/script_funcs_stat_change.h"
#include "battle_anim/script_funcs_status.h"
#include "global/utility.h"

extern const BattleAnimScriptFunc sBattleAnimScriptFuncs[84];

extern const BattleAnimScriptSpriteFunc sBattleAnimSpriteFuncs[33];

extern const BattleAnimScriptSpriteFunc sUnusedSpriteFuncs[1];

void UnusedSpriteFunc();

BattleAnimScriptFunc BattleAnimScript_GetFunc(u32 id)
{
    if (id >= NELEMS(sBattleAnimScriptFuncs)) {
        return NULL;
    }

    return sBattleAnimScriptFuncs[id];
}

BattleAnimScriptSpriteFunc BattleAnimScript_GetSpriteFunc(u32 id)
{
    if (id >= NELEMS(sBattleAnimSpriteFuncs)) {
        return NULL;
    }

    return sBattleAnimSpriteFuncs[id];
}

/* TrainerAI_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py.
   The real BattleSystem/BattleContext layouts (plat/include) are the D/P layouts for every field this uses. */
#include "constants/battle/battle_script.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "constants/rtc.h"
#include "constants/species.h"
#include "constants/string.h"
#include "generated/abilities.h"
#include "generated/game_records.h"
#include "generated/genders.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/trainer.h"

#include "battle/battle_context.h"
#include "battle/battle_lib.h"

#include "flags.h"
#include "math_util.h"

void TrainerAI_Init(BattleSystem *battleSys, BattleContext *battleCtx, u8 battler, u8 initScore)
{
    int i;
    u8 invalidMoves;

    u8 *aiData = (u8 *)&battleCtx->aiContext;
    for (i = 0; i < 0x1cu; i++) {
        aiData[i] = 0;
    }

    for (i = 0; i < 4; i++) {
        if (initScore & 1) {
            battleCtx->aiContext.moveScore[i] = 100;
        } else {
            battleCtx->aiContext.moveScore[i] = 0;
        }

        initScore >>= 1;
    }

    invalidMoves = BattleSystem_CheckInvalidMoves(battleSys, battleCtx, battler, 0, -1);
    for (i = 0; i < 4; i++) {
        if (invalidMoves & FlagIndex(i)) {
            battleCtx->aiContext.moveScore[i] = 0;
        }

        battleCtx->aiContext.moveDamageRolls[i] = 100 - (LCRNG_Next() % 16);
    }

    battleCtx->aiContext.scriptStackSize = 0;

    if (battleSys->battleType & 0x80) {
        battleCtx->aiContext.thinkingMask = 7;
    } else if (battleSys->battleType & 0x100) {
        battleCtx->aiContext.thinkingMask = 0x20000000;
    } else if (battleSys->battleStatusMask & 1) {
        battleCtx->aiContext.thinkingMask = 0x80000000;
    } else {
        battleCtx->aiContext.thinkingMask = battleSys->trainers[battler].header.aiMask;
    }

    if (battleSys->battleType & 2) {
        battleCtx->aiContext.thinkingMask |= 0x80;
    }
}

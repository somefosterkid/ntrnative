/* BattleControllerPlayer_CheckMoveHitOverrides: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "battle/common.h"
#include "constants/battle/moves.h"
#include "constants/battle/system_control.h"
#include "generated/abilities.h"
#include "generated/move_battle_effects.h"
#include "generated/move_flags.h"
#include "generated/move_ranges.h"
#include "generated/moves.h"
#include "struct_defs/battle_system.h"

int BattleControllerPlayer_CheckMoveHitOverrides(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move)
{
    if (battleCtx->battleStatusMask & SYSCTL_FIRST_OF_MULTI_TURN) {
        return 0;
    }

    if (battleCtx->turnFlags[defender].protecting
        && (MOVE_DATA(move).flags & MOVE_FLAG_CAN_PROTECT)
        && (battleCtx->moveStatusFlags & MOVE_STATUS_NO_EFFECTS) == FALSE
        && (move != MOVE_CURSE || Move_IsGhostCurse(battleCtx, move, attacker) == TRUE) // Ghost-Curse can be Protected
        && (Move_IsMultiTurn(battleCtx, move) == FALSE || (battleCtx->battleStatusMask & SYSCTL_LAST_OF_MULTI_TURN))) {
        Battler_UnlockMoveChoice(battleSys, battleCtx, attacker);
        battleCtx->moveStatusFlags |= MOVE_STATUS_PROTECTED;
        return 0;
    }

    if ((battleCtx->battleStatusMask & SYSCTL_NONSTANDARD_ACC_CHECK) == FALSE
        && (MON_IS_LOCKED_ONTO(attacker, defender)
            || Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_NO_GUARD
            || Battler_Ability(battleCtx, battleCtx->defender) == ABILITY_NO_GUARD)) {
        battleCtx->moveStatusFlags &= ~MOVE_STATUS_MISSED;
        return 0;
    }

    if (NO_CLOUD_NINE) {
        if (WEATHER_IS_RAIN && MOVE_DATA(move).effect == BATTLE_EFFECT_THUNDER) {
            battleCtx->moveStatusFlags &= ~MOVE_STATUS_MISSED;
        }

        if (WEATHER_IS_HAIL && MOVE_DATA(move).effect == BATTLE_EFFECT_BLIZZARD) {
            battleCtx->moveStatusFlags &= ~MOVE_STATUS_MISSED;
        }
    }

    if ((battleCtx->moveStatusFlags & MOVE_STATUS_BYPASSED_ACCURACY) == FALSE
        && CURRENT_MOVE_DATA.range != RANGE_OPPONENT_SIDE
        && (((battleCtx->battleStatusMask & SYSCTL_HIT_DURING_FLY) == FALSE && (battleCtx->battleMons[defender].moveEffectsMask & MOVE_EFFECT_AIRBORNE))
            || (battleCtx->battleMons[defender].moveEffectsMask & MOVE_EFFECT_SHADOW_FORCE)
            || ((battleCtx->battleStatusMask & SYSCTL_HIT_DURING_DIG) == FALSE && (battleCtx->battleMons[defender].moveEffectsMask & MOVE_EFFECT_UNDERGROUND))
            || ((battleCtx->battleStatusMask & SYSCTL_HIT_DURING_DIVE) == FALSE && (battleCtx->battleMons[defender].moveEffectsMask & MOVE_EFFECT_UNDERWATER)))) {
        battleCtx->moveStatusFlags |= MOVE_STATUS_SEMI_INVULNERABLE;
    }

    return 0;
}

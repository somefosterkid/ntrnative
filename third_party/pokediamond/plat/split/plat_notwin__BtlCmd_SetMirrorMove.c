/* BtlCmd_SetMirrorMove: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "constants/battle.h"
#include "constants/battle/system_control.h"
#include "constants/narc.h"
#include "generated/battle_actions.h"
#include "generated/move_ranges.h"
#include "generated/moves.h"
#include "math_util.h"
#include "nitro/fs/file.h"
#include "nitro/rtc/common/type.h"
#include "struct_defs/battle_system.h"

#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/battle_script.h"
#include "battle/battle_controller_player.h"
#include "battle/common.h"
#include "constants/battle.h"
#include "constants/battle/moves.h"
#include "constants/battle/system_control.h"
#include "constants/moves.h"
#include "constants/narc.h"
#include "res/battle/scripts/sub_seq.naix"
#include "math_util.h"
void BattleScript_Iter(BattleContext *battleCtx, int i);
void BattleScript_Jump(BattleContext *battleCtx, enum NarcID narcID, int file);

BOOL BtlCmd_SetMirrorMove(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int move = MOVE_NONE;
    int battleType = BattleSystem_GetBattleType(battleSys);

    BattleScript_Iter(battleCtx, 1);

    if (battleCtx->moveCopied[battleCtx->attacker]) {
        move = battleCtx->moveCopied[battleCtx->attacker];
    } else if (battleType & BATTLE_TYPE_DOUBLES) {
        // In double battles, choose randomly.
        move = battleCtx->moveCopiedHit[battleCtx->attacker][0]
            + battleCtx->moveCopiedHit[battleCtx->attacker][1]
            + battleCtx->moveCopiedHit[battleCtx->attacker][2]
            + battleCtx->moveCopiedHit[battleCtx->attacker][3];

        if (move) {
            do {
                move = battleCtx->moveCopiedHit[battleCtx->attacker][LCRNG_Next() % 4];
            } while (move == MOVE_NONE);
        }
    }

    // Mirror Move shares a legality table with Encore
    if (move && Move_CanBeEncored(battleCtx, move) == TRUE) {
        battleCtx->battleStatusMask &= ~SYSCTL_SKIP_ATTACK_MESSAGE;
        battleCtx->battleStatusMask &= ~SYSCTL_PLAYED_MOVE_ANIMATION;
        battleCtx->moveCur = move;
        battleCtx->defender = BattleSystem_Defender(battleSys, battleCtx, battleCtx->attacker, move, TRUE, RANGE_SINGLE_TARGET);

        if (battleCtx->defender == BATTLER_NONE) {
            battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
            BattleScript_Jump(battleCtx, NARC_INDEX_BATTLE__SKILL__SUB_SEQ, subscript_no_target);
        } else {
            ATTACKER_ACTION[BATTLE_ACTION_CHOOSE_TARGET] = battleCtx->defender;
            BattleScript_Jump(battleCtx, NARC_INDEX_BATTLE__SKILL__WAZA_SEQ, move);
        }
    } else {
        battleCtx->selfTurnFlags[battleCtx->attacker].skipPressureCheck = TRUE;
    }

    return FALSE;
}

/* BattleSystem_IsSlot2WaitingForPartner: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "constants/battle.h"
#include "flags.h"
#include "generated/battle_context_params.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/species.h"

u8 BattleSystem_IsSlot2WaitingForPartner(BattleSystem *battleSys, int battler)
{
    if ((BattleSystem_GetBattlerType(battleSys, battler) == BATTLER_TYPE_PLAYER_SIDE_SLOT_2) && ((battleSys->battleType & BATTLE_TYPE_2vs2) == FALSE)) {
        if (battleSys->battleType & BATTLE_TYPE_LINK) {
            if ((battleSys->unread_2440 & FlagIndex(BattleSystem_GetPartner(battleSys, battler))) == FALSE) {
                return 1;
            }
        } else {
            u16 actionTemp = BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_ACTION_TEMP_FOR, 0);

            if ((BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_ACTION_FOR, 0) == 14 && actionTemp > 16) || (BattleContext_Get(battleSys, battleSys->battleCtx, BATTLECTX_SWITCHING_MASK, 0) & FlagIndex(0))) {
                return 0;
            } else {
                return 1;
            }
        }
    }

    return 0;
}

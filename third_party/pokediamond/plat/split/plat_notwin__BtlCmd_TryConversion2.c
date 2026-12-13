/* BtlCmd_TryConversion2: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/common.h"
#include "constants/battle.h"
#include "constants/battle/condition.h"
#include "generated/abilities.h"
#include "generated/battle_mon_params.h"
#include "struct_defs/battle_system.h"

int ov11_02246D1C(BattleContext *battleCtx, int battler);
int BattleScript_Read(BattleContext *battleCtx);
void BattleScript_Iter(BattleContext *battleCtx, int count);
BOOL ov11_02246B58(int index, u8 *atkType, u8 *defType, u8 *typeMulti);
BOOL Move_IsMultiTurn(BattleContext *battleCtx, int move);
int BattleMon_Get(BattleContext *battleCtx, int battler, int paramID, void *data);

BOOL BtlCmd_TryConversion2(BattleSystem *battleSys, BattleContext *battleCtx)
{
    BattleScript_Iter(battleCtx, 1);
    int jumpOnFail = BattleScript_Read(battleCtx);

    if (ov11_02246D1C(battleCtx, battleCtx->attacker) == ABILITY_MULTITYPE) {
        BattleScript_Iter(battleCtx, jumpOnFail);
        return FALSE;
    }

    if (battleCtx->conversion2Move[battleCtx->attacker]
        && battleCtx->conversion2Battler[battleCtx->attacker] != BATTLER_NONE) {
        if (Move_IsMultiTurn(battleCtx, battleCtx->conversion2Move[battleCtx->attacker])
            && (battleCtx->battleMons[battleCtx->conversion2Battler[battleCtx->attacker]].statusVolatile & VOLATILE_CONDITION_MOVE_LOCKED)) {
            BattleScript_Iter(battleCtx, jumpOnFail);
            return FALSE;
        }

        u8 atkType, defType, typeMulti;
        int i, moveType = battleCtx->conversion2Type[battleCtx->attacker];
        for (i = 0; i < 1000; i++) {
            ov11_02246B58(0xFFFF, &atkType, &defType, &typeMulti);

            if (atkType == moveType
                && typeMulti <= TYPE_MULTI_NOT_VERY_EFF
                && BattleMon_Get(battleCtx, battleCtx->attacker, BATTLEMON_TYPE_1, 0) != defType
                && BattleMon_Get(battleCtx, battleCtx->attacker, BATTLEMON_TYPE_2, 0) != defType) {
                ATTACKING_MON.type1 = defType;
                ATTACKING_MON.type2 = defType;
                battleCtx->msgTemp = defType;
                return FALSE;
            }
        }

        i = 0;
        while (ov11_02246B58(i, &atkType, &defType, &typeMulti) == TRUE) {
            if (atkType == moveType
                && typeMulti <= TYPE_MULTI_NOT_VERY_EFF
                && BattleMon_Get(battleCtx, battleCtx->attacker, BATTLEMON_TYPE_1, 0) != defType
                && BattleMon_Get(battleCtx, battleCtx->attacker, BATTLEMON_TYPE_2, 0) != defType) {
                ATTACKING_MON.type1 = defType;
                ATTACKING_MON.type2 = defType;
                battleCtx->msgTemp = defType;
                return FALSE;
            }

            i++;
        }
    }

    BattleScript_Iter(battleCtx, jumpOnFail);
    return FALSE;
}

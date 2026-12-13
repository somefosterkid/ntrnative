#include "pch/global_pch.h"
#define Battler_Ability ov11_02246D1C
#define LCRNG_Next LCRandom
#include "battle/battle_lib.h"
#include <nitro.h>
#include <string.h>
#include "constants/battle.h"
#include "constants/battle/battle_script.h"
#include "constants/communication/comm_error.h"
#include "constants/flavor.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/sound.h"
#include "constants/species.h"
#include "constants/string.h"
#include "generated/abilities.h"
#include "generated/game_records.h"
#include "generated/genders.h"
#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/fraction.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_display.h"
#include "battle/battle_mon.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "charcode_util.h"
#include "comm_manager.h"
#include "flags.h"
#include "heap.h"
#include "item.h"
#include "move_table.h"
#include "narc.h"
#include "party.h"
#include "pokedex_data_index.h"
#include "pokedex_heightweight.h"
#include "pokemon.h"
#include "string_gf.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "unk_0208C098.h"
#include "res/battle/scripts/sub_seq.naix"
#include "res/text/bank/battle_strings.h"
#include "constants/battle.h"
#include "res/battle/scripts/sub_seq.naix"
#include "struct_defs/fraction.h"
u16 LCRandom(void);
extern const u8 ov11_0225E24C[8];
extern const Fraction ov11_0225E284[];
#define sSpeedHalvingItemEffects ov11_0225E24C
#define sStatStageBoosts ov11_0225E284
u8 BattleSystem_CompareBattlerSpeed(BattleSystem *battleSys, BattleContext *battleCtx, int battler1, int battler2, BOOL ignoreQuickClaw)
{
    u8 result = COMPARE_SPEED_FASTER;
    u32 battler1Speed, battler2Speed;
    u16 battler1Move = 0, battler2Move = 0;
    u8 battler1ItemEffect, battler1ItemParam;
    u8 battler2ItemEffect, battler2ItemParam;
    s8 battler1Priority = 0, battler2Priority = 0;
    u8 battler1QuickClaw = 0, battler2QuickClaw = 0;
    u8 battler1LaggingTail = 0, battler2LaggingTail = 0;
    int battler1Action, battler2Action;
    int battler1MoveSlot, battler2MoveSlot;
    int battler1Ability, battler2Ability;
    int battler1SpeedStage, battler2SpeedStage;
    int i;

    // If either battler is dead, short-circuit to preferring the other
    if (battleCtx->battleMons[battler1].curHP == 0 && battleCtx->battleMons[battler2].curHP) {
        return 1;
    }

    if (battleCtx->battleMons[battler1].curHP && battleCtx->battleMons[battler2].curHP == 0) {
        return 0;
    }

    battler1Ability = Battler_Ability(battleCtx, battler1);
    battler2Ability = Battler_Ability(battleCtx, battler2);
    battler1ItemEffect = Battler_HeldItemEffect(battleCtx, battler1);
    battler1ItemParam = Battler_HeldItemPower(battleCtx, battler1, ITEM_POWER_CHECK_ALL);
    battler2ItemEffect = Battler_HeldItemEffect(battleCtx, battler2);
    battler2ItemParam = Battler_HeldItemPower(battleCtx, battler2, ITEM_POWER_CHECK_ALL);
    battler1SpeedStage = battleCtx->battleMons[battler1].statBoosts[BATTLE_STAT_SPEED];
    battler2SpeedStage = battleCtx->battleMons[battler2].statBoosts[BATTLE_STAT_SPEED];

    if (Battler_Ability(battleCtx, battler1) == ABILITY_SIMPLE) {
        battler1SpeedStage = 6 + (battler1SpeedStage - 6) * 2;

        if (battler1SpeedStage > 12) {
            battler1SpeedStage = 12;
        }

        if (battler1SpeedStage < 0) {
            battler1SpeedStage = 0;
        }
    }
    if (Battler_Ability(battleCtx, battler2) == ABILITY_SIMPLE) {
        battler2SpeedStage = 6 + (battler2SpeedStage - 6) * 2;

        if (battler2SpeedStage > 12) {
            battler2SpeedStage = 12;
        }

        if (battler2SpeedStage < 0) {
            battler2SpeedStage = 0;
        }
    }

    battler1Speed = battleCtx->battleMons[battler1].speed * sStatStageBoosts[battler1SpeedStage].numerator / sStatStageBoosts[battler1SpeedStage].denominator;
    battler2Speed = battleCtx->battleMons[battler2].speed * sStatStageBoosts[battler2SpeedStage].numerator / sStatStageBoosts[battler2SpeedStage].denominator;

    if (NO_CLOUD_NINE) {
        if ((battler1Ability == ABILITY_SWIFT_SWIM && WEATHER_IS_RAIN)
            || (battler1Ability == ABILITY_CHLOROPHYLL && WEATHER_IS_SUN)) {
            battler1Speed *= 2;
        }

        if ((battler2Ability == ABILITY_SWIFT_SWIM && WEATHER_IS_RAIN)
            || (battler2Ability == ABILITY_CHLOROPHYLL && WEATHER_IS_SUN)) {
            battler2Speed *= 2;
        }
    }

    for (i = 0; i < NELEMS(sSpeedHalvingItemEffects); i++) {
        // The speed-halving effect of these items are not ignored by any negation effect
        if (BattleSystem_GetItemData(battleCtx, battleCtx->battleMons[battler1].heldItem, ITEM_PARAM_HOLD_EFFECT) == sSpeedHalvingItemEffects[i]) {
            battler1Speed /= 2;
            break;
        }
    }

    if (battler1ItemEffect == HOLD_EFFECT_CHOICE_SPEED) {
        battler1Speed = battler1Speed * 15 / 10;
    }

    if (battler1ItemEffect == HOLD_EFFECT_DITTO_SPEED_UP
        && battleCtx->battleMons[battler1].species == SPECIES_DITTO) {
        battler1Speed *= 2;
    }

    if (battler1Ability == ABILITY_QUICK_FEET && (battleCtx->battleMons[battler1].status & MON_CONDITION_ANY)) {
        battler1Speed = battler1Speed * 15 / 10;
    } else if (battleCtx->battleMons[battler1].status & MON_CONDITION_PARALYSIS) {
        battler1Speed /= 4;
    }

    if (battler1Ability == ABILITY_SLOW_START
        && battleCtx->totalTurns - battleCtx->battleMons[battler1].moveEffectsData.slowStartTurnNumber < 5) {
        battler1Speed /= 2;
    }

    if (battler1Ability == ABILITY_UNBURDEN
        && battleCtx->battleMons[battler1].moveEffectsData.canUnburden
        && battleCtx->battleMons[battler1].heldItem == ITEM_NONE) {
        battler1Speed *= 2;
    }

    if (battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, battler1)] & SIDE_CONDITION_TAILWIND) {
        battler1Speed *= 2;
    }

    if (battler1ItemEffect == HOLD_EFFECT_SOMETIMES_PRIORITY) {
        if (battleCtx->speedRand[battler1] % (100 / battler1ItemParam) == 0) {
            battler1QuickClaw = 1;

            if (ignoreQuickClaw == FALSE) {
                battleCtx->battleMons[battler1].moveEffectsData.quickClaw = 1;
            }
        }
    }

    if (battleCtx->battleMons[battler1].moveEffectsData.custapBerry) {
        battler1QuickClaw = 1;
    }

    if (battler1ItemEffect == HOLD_EFFECT_PRIORITY_DOWN) {
        battler1LaggingTail = 1;
    }

    for (i = 0; i < NELEMS(sSpeedHalvingItemEffects); i++) {
        // The speed-halving effect of these items are not ignored by any negation effect
        if (BattleSystem_GetItemData(battleCtx, battleCtx->battleMons[battler2].heldItem, ITEM_PARAM_HOLD_EFFECT) == sSpeedHalvingItemEffects[i]) {
            battler2Speed /= 2;
            break;
        }
    }

    if (battler2ItemEffect == HOLD_EFFECT_CHOICE_SPEED) {
        battler2Speed = battler2Speed * 15 / 10;
    }

    if (battler2ItemEffect == HOLD_EFFECT_DITTO_SPEED_UP
        && battleCtx->battleMons[battler2].species == SPECIES_DITTO) {
        battler2Speed *= 2;
    }

    if (battler2Ability == ABILITY_QUICK_FEET && (battleCtx->battleMons[battler2].status & MON_CONDITION_ANY)) {
        battler2Speed = battler2Speed * 15 / 10;
    } else if (battleCtx->battleMons[battler2].status & MON_CONDITION_PARALYSIS) {
        battler2Speed /= 4;
    }

    if (battler2Ability == ABILITY_SLOW_START
        && battleCtx->totalTurns - battleCtx->battleMons[battler2].moveEffectsData.slowStartTurnNumber < 5) {
        battler2Speed /= 2;
    }

    if (battler2Ability == ABILITY_UNBURDEN
        && battleCtx->battleMons[battler2].moveEffectsData.canUnburden
        && battleCtx->battleMons[battler2].heldItem == ITEM_NONE) {
        battler2Speed *= 2;
    }

    if (battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, battler2)] & SIDE_CONDITION_TAILWIND) {
        battler2Speed *= 2;
    }

    if (battler2ItemEffect == HOLD_EFFECT_SOMETIMES_PRIORITY) {
        if (battleCtx->speedRand[battler2] % (100 / battler2ItemParam) == 0) {
            battler2QuickClaw = 1;

            if (ignoreQuickClaw == FALSE) {
                battleCtx->battleMons[battler2].moveEffectsData.quickClaw = 1;
            }
        }
    }

    if (battleCtx->battleMons[battler2].moveEffectsData.custapBerry) {
        battler2QuickClaw = 1;
    }

    if (battler2ItemEffect == HOLD_EFFECT_PRIORITY_DOWN) {
        battler2LaggingTail = 1;
    }

    battleCtx->monSpeedValues[battler1] = battler1Speed;
    battleCtx->monSpeedValues[battler2] = battler2Speed;

    if (ignoreQuickClaw == FALSE) {
        battler1Action = battleCtx->battlerActions[battler1][BATTLE_ACTION_SELECTED_COMMAND];
        battler2Action = battleCtx->battlerActions[battler2][BATTLE_ACTION_SELECTED_COMMAND];
        battler1MoveSlot = battleCtx->moveSlot[battler1];
        battler2MoveSlot = battleCtx->moveSlot[battler2];

        if (battler1Action == PLAYER_INPUT_FIGHT) {
            if (battleCtx->turnFlags[battler1].struggling) {
                battler1Move = MOVE_STRUGGLE;
            } else {
                battler1Move = BattleMon_Get(battleCtx, battler1, BATTLEMON_MOVE_1 + battler1MoveSlot, NULL);
            }
        }

        if (battler2Action == PLAYER_INPUT_FIGHT) {
            if (battleCtx->turnFlags[battler2].struggling) {
                battler2Move = MOVE_STRUGGLE;
            } else {
                battler2Move = BattleMon_Get(battleCtx, battler2, BATTLEMON_MOVE_1 + battler2MoveSlot, NULL);
            }
        }

        battler1Priority = MOVE_DATA(battler1Move).priority;
        battler2Priority = MOVE_DATA(battler2Move).priority;
    }

    if (battler1Priority == battler2Priority) {
        if (battler1QuickClaw && battler2QuickClaw) {
            if (battler1Speed < battler2Speed) {
                result = COMPARE_SPEED_SLOWER;
            } else if (battler1Speed == battler2Speed && (LCRNG_Next() & 1)) {
                result = COMPARE_SPEED_TIE;
            }
        } else if (battler1QuickClaw == FALSE && battler2QuickClaw) {
            result = COMPARE_SPEED_SLOWER;
        } else if (battler1QuickClaw && battler2QuickClaw == FALSE) {
            result = COMPARE_SPEED_FASTER;
        } else if (battler1LaggingTail && battler2LaggingTail) {
            if (battler1Speed > battler2Speed) {
                result = COMPARE_SPEED_SLOWER;
            } else if (battler1Speed == battler2Speed && (LCRNG_Next() & 1)) {
                result = COMPARE_SPEED_TIE;
            }
        } else if (battler1LaggingTail && battler2LaggingTail == FALSE) {
            result = COMPARE_SPEED_SLOWER;
        } else if (battler1LaggingTail == FALSE && battler2LaggingTail) {
            result = COMPARE_SPEED_FASTER;
        } else if (battler1Ability == ABILITY_STALL && battler2Ability == ABILITY_STALL) {
            if (battler1Speed > battler2Speed) {
                result = COMPARE_SPEED_SLOWER;
            } else if (battler1Speed == battler2Speed && (LCRNG_Next() & 1)) {
                result = COMPARE_SPEED_TIE;
            }
        } else if (battler1Ability == ABILITY_STALL && battler2Ability != ABILITY_STALL) {
            result = COMPARE_SPEED_SLOWER;
        } else if (battler1Ability != ABILITY_STALL && battler2Ability == ABILITY_STALL) {
            result = COMPARE_SPEED_FASTER;
        } else if (battleCtx->fieldConditionsMask & FIELD_CONDITION_TRICK_ROOM) {
            if (battler1Speed > battler2Speed) {
                result = COMPARE_SPEED_SLOWER;
            }

            if (battler1Speed == battler2Speed && (LCRNG_Next() & 1)) {
                result = COMPARE_SPEED_TIE;
            }
        } else {
            if (battler1Speed < battler2Speed) {
                result = COMPARE_SPEED_SLOWER;
            }

            if (battler1Speed == battler2Speed && (LCRNG_Next() & 1)) {
                result = COMPARE_SPEED_TIE;
            }
        }
    } else if (battler1Priority < battler2Priority) {
        result = COMPARE_SPEED_SLOWER;
    }

    return result;
}

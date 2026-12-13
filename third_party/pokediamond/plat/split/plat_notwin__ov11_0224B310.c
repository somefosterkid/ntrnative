/* ov11_0224B310: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "constants/battle.h"
#include "constants/battle/battle_script.h"
#include "constants/battle/condition.h"
#include "constants/battle/moves.h"
#include "generated/abilities.h"
#include "generated/battle_context_params.h"
#include "generated/battle_mon_params.h"
#include "generated/genders.h"
#include "generated/item_hold_effects.h"
#include "generated/move_battle_effects.h"
#include "generated/move_classes.h"
#include "generated/move_ranges.h"
#include "generated/moves.h"
#include "generated/pokemon_types.h"
#include "generated/species.h"
#include "global/assert.h"
#include "item.h"
#include "nitro/pxi/common/fifo.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/fraction.h"

#include "../notwin/ov11_0224B310.h"

extern const ItemEffectTypePair sTypeBoostingItems[33];
extern const u16 sPunchingMoves[15];
extern const Fraction sStatStageBoosts[13];

int ov11_0224B310(BattleSystem *battleSys,
    BattleContext *battleCtx,
    int move,
    u32 sideConditions,
    u32 fieldConditions,
    u16 inPower,
    u8 inType,
    u8 attacker,
    u8 defender,
    u8 criticalMul)
{
    // vars have to all be declared C89-style to match
    int i;
    s32 damage = 0;
    s32 stageDivisor = 0;
    u8 moveType;
    u8 moveClass;
    u16 attackStat;
    u16 defenseStat;
    u16 spAttackStat;
    u16 spDefenseStat;
    s8 attackStage;
    s8 defenseStage;
    s8 spAttackStage;
    s8 spDefenseStage;
    u8 attackerLevel;
    u16 movePower;
    u16 itemTmp;
    u32 battleType;
    u16 attackerSpecies;
    u16 defenderSpecies;
    s16 attackerCurHP;
    s16 defenderCurHP;
    u16 attackerMaxHP;
    u16 defenderMaxHP;
    u32 attackerStatusMask;
    u32 defenderStatusMask;
    int attackerAbility;
    int defenderAbility;
    u8 attackerGender;
    u8 defenderGender;
    u8 attackerType1;
    u8 defenderType1;
    u8 attackerType2;
    u8 defenderType2;
    int attackerHeldItemEffect;
    int attackerHeldItemPower;
    int defenderHeldItemEffect;
    int defenderHeldItemPower;

    GF_ASSERT(criticalMul == 1 || criticalMul > 1);

    attackStat = BattleMon_Get(battleCtx, attacker, BATTLEMON_ATTACK, NULL);
    defenseStat = BattleMon_Get(battleCtx, defender, BATTLEMON_DEFENSE, NULL);
    spAttackStat = BattleMon_Get(battleCtx, attacker, BATTLEMON_SP_ATTACK, NULL);
    spDefenseStat = BattleMon_Get(battleCtx, defender, BATTLEMON_SP_DEFENSE, NULL);
    attackStage = BattleMon_Get(battleCtx, attacker, BATTLEMON_ATTACK_STAGE, NULL) - DEFAULT_STAT_STAGE;
    defenseStage = BattleMon_Get(battleCtx, defender, BATTLEMON_DEFENSE_STAGE, NULL) - DEFAULT_STAT_STAGE;
    spAttackStage = BattleMon_Get(battleCtx, attacker, BATTLEMON_SP_ATTACK_STAGE, NULL) - DEFAULT_STAT_STAGE;
    spDefenseStage = BattleMon_Get(battleCtx, defender, BATTLEMON_SP_DEFENSE_STAGE, NULL) - DEFAULT_STAT_STAGE;
    attackerLevel = BattleMon_Get(battleCtx, attacker, BATTLEMON_LEVEL, NULL);

    attackerSpecies = BattleMon_Get(battleCtx, attacker, BATTLEMON_SPECIES, NULL);
    defenderSpecies = BattleMon_Get(battleCtx, defender, BATTLEMON_SPECIES, NULL);
    attackerCurHP = BattleMon_Get(battleCtx, attacker, BATTLEMON_CUR_HP, NULL);
    defenderCurHP = BattleMon_Get(battleCtx, defender, BATTLEMON_CUR_HP, NULL);
    attackerMaxHP = BattleMon_Get(battleCtx, attacker, BATTLEMON_MAX_HP, NULL);
    defenderMaxHP = BattleMon_Get(battleCtx, defender, BATTLEMON_MAX_HP, NULL);
    attackerStatusMask = BattleMon_Get(battleCtx, attacker, BATTLEMON_STATUS, NULL);
    defenderStatusMask = BattleMon_Get(battleCtx, defender, BATTLEMON_STATUS, NULL);
    attackerAbility = Battler_Ability(battleCtx, attacker);
    defenderAbility = Battler_Ability(battleCtx, defender);
    attackerGender = BattleMon_Get(battleCtx, attacker, BATTLEMON_GENDER, NULL);
    defenderGender = BattleMon_Get(battleCtx, defender, BATTLEMON_GENDER, NULL);
    attackerType1 = BattleMon_Get(battleCtx, attacker, BATTLEMON_TYPE_1, NULL);
    defenderType1 = BattleMon_Get(battleCtx, defender, BATTLEMON_TYPE_1, NULL);
    attackerType2 = BattleMon_Get(battleCtx, attacker, BATTLEMON_TYPE_2, NULL);
    defenderType2 = BattleMon_Get(battleCtx, defender, BATTLEMON_TYPE_2, NULL);

    itemTmp = Battler_HeldItem(battleCtx, attacker);
    attackerHeldItemEffect = BattleSystem_GetItemData(battleCtx, itemTmp, ITEM_PARAM_HOLD_EFFECT);
    attackerHeldItemPower = BattleSystem_GetItemData(battleCtx, itemTmp, ITEM_PARAM_EFFECT_PARAM);

    itemTmp = Battler_HeldItem(battleCtx, defender);
    defenderHeldItemEffect = BattleSystem_GetItemData(battleCtx, itemTmp, ITEM_PARAM_HOLD_EFFECT);
    defenderHeldItemPower = BattleSystem_GetItemData(battleCtx, itemTmp, ITEM_PARAM_EFFECT_PARAM);

    battleType = BattleSystem_GetBattleType(battleSys);

    // Assign power; prefer the input power (used by variable-power moves, e.g. Gyro Ball)
    if (inPower == 0) {
        movePower = MOVE_DATA(move).power;
    } else {
        movePower = inPower;
    }

    if (attackerAbility == ABILITY_NORMALIZE) {
        moveType = TYPE_NORMAL;
    } else if (inType == TYPE_NORMAL) {
        moveType = MOVE_DATA(move).type;
    } else {
        moveType = inType & 0x3F;
    }

    GF_ASSERT(battleCtx->powerMul >= 10);
    movePower = movePower * battleCtx->powerMul / 10;

    if ((battleCtx->battleMons[attacker].moveEffectsMask & MOVE_EFFECT_CHARGE) && moveType == TYPE_ELECTRIC) {
        movePower *= 2;
    }

    if (battleCtx->turnFlags[attacker].helpingHand) {
        movePower = movePower * 15 / 10;
    }

    if (attackerAbility == ABILITY_TECHNICIAN
        && move != MOVE_STRUGGLE
        && movePower <= 60) {
        movePower = movePower * 15 / 10;
    }

    moveClass = MOVE_DATA(move).class;

    if (attackerAbility == ABILITY_HUGE_POWER || attackerAbility == ABILITY_PURE_POWER) {
        attackStat = attackStat * 2;
    }
    if (attackerAbility == ABILITY_SLOW_START
        && BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, 0)
                - BattleMon_Get(battleCtx, attacker, BATTLEMON_SLOW_START_TURN_NUMBER, NULL)
            < 5) {
        attackStat /= 2;
    }

    for (i = 0; i < 33u; i++) {
        if (attackerHeldItemEffect == sTypeBoostingItems[i].itemEffect
            && moveType == sTypeBoostingItems[i].type) {
            movePower = movePower * (100 + attackerHeldItemPower) / 100;
            break;
        }
    }

    if (attackerHeldItemEffect == HOLD_EFFECT_CHOICE_ATK) {
        attackStat = attackStat * 150 / 100;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_CHOICE_SPATK) {
        spAttackStat = spAttackStat * 150 / 100;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_LATI_SPECIAL
        && (battleType & BATTLE_TYPE_FRONTIER) == FALSE
        && (attackerSpecies == SPECIES_LATIOS || attackerSpecies == SPECIES_LATIAS)) {
        spAttackStat = spAttackStat * 150 / 100;
    }
    if (defenderHeldItemEffect == HOLD_EFFECT_LATI_SPECIAL
        && (battleType & BATTLE_TYPE_FRONTIER) == FALSE
        && (defenderSpecies == SPECIES_LATIOS || defenderSpecies == SPECIES_LATIAS)) {
        spDefenseStat = spDefenseStat * 150 / 100;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_CLAMPERL_SPATK
        && attackerSpecies == SPECIES_CLAMPERL) {
        spAttackStat *= 2;
    }
    if (defenderHeldItemEffect == HOLD_EFFECT_CLAMPERL_SPDEF
        && defenderSpecies == SPECIES_CLAMPERL) {
        spDefenseStat *= 2;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_PIKA_SPATK_UP
        && attackerSpecies == SPECIES_PIKACHU) {
        movePower *= 2;
    }
    if (defenderHeldItemEffect == HOLD_EFFECT_DITTO_DEF_UP
        && defenderSpecies == SPECIES_DITTO) {
        defenseStat *= 2;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_CUBONE_ATK_UP
        && (attackerSpecies == SPECIES_CUBONE || attackerSpecies == SPECIES_MAROWAK)) {
        attackStat *= 2;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_DIALGA_BOOST
        && (moveType == TYPE_DRAGON || moveType == TYPE_STEEL)
        && attackerSpecies == SPECIES_DIALGA) {
        movePower = movePower * (100 + attackerHeldItemPower) / 100;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_PALKIA_BOOST
        && (moveType == TYPE_DRAGON || moveType == TYPE_WATER)
        && attackerSpecies == SPECIES_PALKIA) {
        movePower = movePower * (100 + attackerHeldItemPower) / 100;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_POWER_UP_PHYS
        && moveClass == CLASS_PHYSICAL) {
        movePower = movePower * (100 + attackerHeldItemPower) / 100;
    }
    if (attackerHeldItemEffect == HOLD_EFFECT_POWER_UP_SPEC
        && moveClass == CLASS_SPECIAL) {
        movePower = movePower * (100 + attackerHeldItemPower) / 100;
    }

    if (Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_THICK_FAT) == TRUE
        && (moveType == TYPE_FIRE || moveType == TYPE_ICE)) {
        movePower /= 2;
    }

    if (attackerAbility == ABILITY_HUSTLE) {
        attackStat = attackStat * 150 / 100;
    }
    if (attackerAbility == ABILITY_GUTS && attackerStatusMask) {
        attackStat = attackStat * 150 / 100;
    }

    if (Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_MARVEL_SCALE) == TRUE
        && defenderStatusMask) {
        defenseStat = defenseStat * 150 / 100;
    }

    if (attackerAbility == ABILITY_PLUS
        && BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS_OUR_SIDE, attacker, ABILITY_MINUS)) {
        spAttackStat = spAttackStat * 150 / 100;
    }
    if (attackerAbility == ABILITY_MINUS
        && BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS_OUR_SIDE, attacker, ABILITY_PLUS)) {
        spAttackStat = spAttackStat * 150 / 100;
    }

    if (moveType == TYPE_ELECTRIC
        && BattleSystem_AnyBattlersWithMoveEffect(battleSys, battleCtx, MOVE_EFFECT_MUD_SPORT)) {
        movePower /= 2;
    }
    if (moveType == TYPE_FIRE
        && BattleSystem_AnyBattlersWithMoveEffect(battleSys, battleCtx, MOVE_EFFECT_WATER_SPORT)) {
        movePower /= 2;
    }

    if (moveType == TYPE_GRASS
        && attackerAbility == ABILITY_OVERGROW
        && attackerCurHP <= (attackerMaxHP / 3)) {
        movePower = movePower * 150 / 100;
    }
    if (moveType == TYPE_FIRE
        && attackerAbility == ABILITY_BLAZE
        && attackerCurHP <= (attackerMaxHP / 3)) {
        movePower = movePower * 150 / 100;
    }
    if (moveType == TYPE_WATER
        && attackerAbility == ABILITY_TORRENT
        && attackerCurHP <= (attackerMaxHP / 3)) {
        movePower = movePower * 150 / 100;
    }
    if (moveType == TYPE_BUG
        && attackerAbility == ABILITY_SWARM
        && attackerCurHP <= (attackerMaxHP / 3)) {
        movePower = movePower * 150 / 100;
    }

    if (moveType == TYPE_FIRE
        && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_HEATPROOF) == TRUE) {
        movePower /= 2;
    }
    if (moveType == TYPE_FIRE
        && Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_DRY_SKIN) == TRUE) {
        movePower = movePower * 125 / 100;
    }

    if (attackerAbility == ABILITY_SIMPLE) {
        attackStage *= 2;
        if (attackStage < MIN_STAT_STAGE - DEFAULT_STAT_STAGE) {
            attackStage = MIN_STAT_STAGE - DEFAULT_STAT_STAGE;
        }
        if (attackStage > MAX_STAT_STAGE - DEFAULT_STAT_STAGE) {
            attackStage = MAX_STAT_STAGE - DEFAULT_STAT_STAGE;
        }

        spAttackStage *= 2;
        if (spAttackStage < MIN_STAT_STAGE - DEFAULT_STAT_STAGE) {
            spAttackStage = MIN_STAT_STAGE - DEFAULT_STAT_STAGE;
        }
        if (spAttackStage > MAX_STAT_STAGE - DEFAULT_STAT_STAGE) {
            spAttackStage = MAX_STAT_STAGE - DEFAULT_STAT_STAGE;
        }
    }

    if (Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_SIMPLE) == TRUE) {
        defenseStage *= 2;
        if (defenseStage < MIN_STAT_STAGE - DEFAULT_STAT_STAGE) {
            defenseStage = MIN_STAT_STAGE - DEFAULT_STAT_STAGE;
        }
        if (defenseStage > MAX_STAT_STAGE - DEFAULT_STAT_STAGE) {
            defenseStage = MAX_STAT_STAGE - DEFAULT_STAT_STAGE;
        }

        spDefenseStage *= 2;
        if (spDefenseStage < MIN_STAT_STAGE - DEFAULT_STAT_STAGE) {
            spDefenseStage = MIN_STAT_STAGE - DEFAULT_STAT_STAGE;
        }
        if (spDefenseStage > MAX_STAT_STAGE - DEFAULT_STAT_STAGE) {
            spDefenseStage = MAX_STAT_STAGE - DEFAULT_STAT_STAGE;
        }
    }

    if (Battler_IgnorableAbility(battleCtx, attacker, defender, ABILITY_UNAWARE) == TRUE) {
        attackStage = 0;
        spAttackStage = 0;
    }

    if (attackerAbility == ABILITY_UNAWARE) {
        defenseStage = 0;
        spDefenseStage = 0;
    }

    attackStage += DEFAULT_STAT_STAGE;
    defenseStage += DEFAULT_STAT_STAGE;
    spAttackStage += DEFAULT_STAT_STAGE;
    spDefenseStage += DEFAULT_STAT_STAGE;

    if (attackerAbility == ABILITY_RIVALRY
        && attackerGender == defenderGender
        && attackerGender != GENDER_NONE
        && defenderGender != GENDER_NONE) {
        movePower = movePower * 125 / 100;
    }
    if (attackerAbility == ABILITY_RIVALRY
        && attackerGender != defenderGender
        && attackerGender != GENDER_NONE
        && defenderGender != GENDER_NONE) {
        movePower = movePower * 75 / 100;
    }

    for (i = 0; i < 15u; i++) {
        if (sPunchingMoves[i] == move && attackerAbility == ABILITY_IRON_FIST) {
            movePower = movePower * 12 / 10;
            break;
        }
    }

    if (NO_CLOUD_NINE) {
        if ((fieldConditions & FIELD_CONDITION_SUNNY) && attackerAbility == ABILITY_SOLAR_POWER) {
            spAttackStat = spAttackStat * 15 / 10;
        }

        if ((fieldConditions & FIELD_CONDITION_SANDSTORM)
            && (defenderType1 == TYPE_ROCK || defenderType2 == TYPE_ROCK)) {
            spDefenseStat = spDefenseStat * 15 / 10;
        }

        if ((fieldConditions & FIELD_CONDITION_SUNNY)
            && BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS_OUR_SIDE, attacker, ABILITY_FLOWER_GIFT)) {
            attackStat = attackStat * 15 / 10;
        }

        if ((fieldConditions & FIELD_CONDITION_SUNNY)
            && Battler_Ability(battleCtx, attacker) != ABILITY_MOLD_BREAKER
            && BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS_OUR_SIDE, defender, ABILITY_FLOWER_GIFT)) {
            spDefenseStat = spDefenseStat * 15 / 10;
        }
    }

    if (MOVE_DATA(move).effect == BATTLE_EFFECT_HALVE_DEFENSE) {
        defenseStat = defenseStat / 2;
    }

    if (moveClass == CLASS_PHYSICAL) {
        if (criticalMul > 1) {
            if (attackStage > DEFAULT_STAT_STAGE) {
                damage = attackStat * sStatStageBoosts[attackStage].numerator;
                damage /= sStatStageBoosts[attackStage].denominator;
            } else {
                damage = attackStat;
            }
        } else {
            damage = attackStat * sStatStageBoosts[attackStage].numerator;
            damage /= sStatStageBoosts[attackStage].denominator;
        }

        damage *= movePower;
        damage *= (attackerLevel * 2 / 5 + 2);

        if (criticalMul > 1) {
            if (defenseStage < DEFAULT_STAT_STAGE) {
                stageDivisor = defenseStat * sStatStageBoosts[defenseStage].numerator;
                stageDivisor /= sStatStageBoosts[defenseStage].denominator;
            } else {
                stageDivisor = defenseStat;
            }
        } else {
            stageDivisor = defenseStat * sStatStageBoosts[defenseStage].numerator;
            stageDivisor /= sStatStageBoosts[defenseStage].denominator;
        }

        damage /= stageDivisor;
        damage /= 50;

        if ((attackerStatusMask & MON_CONDITION_BURN) && attackerAbility != ABILITY_GUTS) {
            damage /= 2;
        }

        if ((sideConditions & SIDE_CONDITION_REFLECT) != FALSE
            && criticalMul == 1
            && MOVE_DATA(move).effect != BATTLE_EFFECT_REMOVE_SCREENS) {
            if ((battleType & BATTLE_TYPE_DOUBLES)
                && BattleSystem_CountAliveBattlers(battleSys, battleCtx, TRUE, defender) == 2) {
                damage = damage * 2 / 3;
            } else {
                damage /= 2;
            }
        }
    } else if (moveClass == CLASS_SPECIAL) {
        if (criticalMul > 1) {
            if (spAttackStage > DEFAULT_STAT_STAGE) {
                damage = spAttackStat * sStatStageBoosts[spAttackStage].numerator;
                damage /= sStatStageBoosts[spAttackStage].denominator;
            } else {
                damage = spAttackStat;
            }
        } else {
            damage = spAttackStat * sStatStageBoosts[spAttackStage].numerator;
            damage /= sStatStageBoosts[spAttackStage].denominator;
        }

        damage *= movePower;
        damage *= (attackerLevel * 2 / 5 + 2);

        if (criticalMul > 1) {
            if (spDefenseStage < DEFAULT_STAT_STAGE) {
                stageDivisor = spDefenseStat * sStatStageBoosts[spDefenseStage].numerator;
                stageDivisor /= sStatStageBoosts[spDefenseStage].denominator;
            } else {
                stageDivisor = spDefenseStat;
            }
        } else {
            stageDivisor = spDefenseStat * sStatStageBoosts[spDefenseStage].numerator;
            stageDivisor /= sStatStageBoosts[spDefenseStage].denominator;
        }

        damage /= stageDivisor;
        damage /= 50;

        if ((sideConditions & SIDE_CONDITION_LIGHT_SCREEN) != FALSE
            && criticalMul == 1
            && MOVE_DATA(move).effect != BATTLE_EFFECT_REMOVE_SCREENS) {
            if ((battleType & BATTLE_TYPE_DOUBLES)
                && BattleSystem_CountAliveBattlers(battleSys, battleCtx, TRUE, defender) == 2) {
                damage = damage * 2 / 3;
            } else {
                damage /= 2;
            }
        }
    }

    if ((battleType & BATTLE_TYPE_DOUBLES)
        && MOVE_DATA(move).range == RANGE_ADJACENT_OPPONENTS
        && BattleSystem_CountAliveBattlers(battleSys, battleCtx, TRUE, defender) == 2) {
        damage = damage * 3 / 4;
    }
    if ((battleType & BATTLE_TYPE_DOUBLES)
        && MOVE_DATA(move).range == RANGE_ALL_ADJACENT
        && BattleSystem_CountAliveBattlers(battleSys, battleCtx, FALSE, defender) >= 2) {
        damage = damage * 3 / 4;
    }

    if (NO_CLOUD_NINE) {
        if (fieldConditions & FIELD_CONDITION_RAINING) {
            switch (moveType) {
            case TYPE_FIRE:
                damage /= 2;
                break;
            case TYPE_WATER:
                damage = damage * 15 / 10;
                break;
            }
        }

        if ((fieldConditions & FIELD_CONDITION_SOLAR_DOWN) && move == MOVE_SOLAR_BEAM) {
            damage /= 2;
        }

        if (fieldConditions & FIELD_CONDITION_SUNNY) {
            switch (moveType) {
            case TYPE_FIRE:
                damage = damage * 15 / 10;
                break;
            case TYPE_WATER:
                damage /= 2;
                break;
            }
        }
    }

    if (BattleMon_Get(battleCtx, attacker, BATTLEMON_FLASH_FIRE, NULL) && moveType == TYPE_FIRE) {
        damage = damage * 15 / 10;
    }

    return damage + 2;
}

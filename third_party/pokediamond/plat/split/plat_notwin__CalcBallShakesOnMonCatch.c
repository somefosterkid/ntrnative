/* CalcBallShakesOnMonCatch: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "constants/battle.h"
#include "constants/battle/condition.h"
#include "generated/battle_mon_params.h"
#include "generated/battle_terrains.h"
#include "generated/items.h"
#include "generated/pokemon_types.h"
#include "generated/species_data_params.h"
#include "generated/time_of_day.h"
#include "math_util.h"
#include "pokemon.h"
#include "struct_defs/battle_system.h"

extern const u8 ov11_0225DC28[];
extern const struct { u8 numerator; u8 denominator; } ov11_0225DCF0[];

int CalcBallShakesOnMonCatch(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_ALWAYS_CATCH) {
        return 4;
    }

    u32 speciesMod;
    if (battleCtx->msgItemTemp == ITEM_SAFARI_BALL) {
        speciesMod = SpeciesData_GetSpeciesValue(battleCtx->battleMons[battleCtx->defender].species, SPECIES_DATA_CATCH_RATE);
        speciesMod = speciesMod * ov11_0225DCF0[battleCtx->safariCatchStage].numerator / ov11_0225DCF0[battleCtx->safariCatchStage].denominator;
    } else {
        speciesMod = SpeciesData_GetSpeciesValue(battleCtx->battleMons[battleCtx->defender].species, SPECIES_DATA_CATCH_RATE);
    }

    u32 ballMod = 10;
    int type1 = BattleMon_Get(battleCtx, battleCtx->defender, BATTLEMON_TYPE_1, NULL);
    int type2 = BattleMon_Get(battleCtx, battleCtx->defender, BATTLEMON_TYPE_2, NULL);

    if (battleCtx->msgItemTemp > ITEM_SAFARI_BALL) {
        switch (battleCtx->msgItemTemp) {
        case ITEM_NET_BALL:
            if (type1 == TYPE_WATER || type2 == TYPE_WATER
                || type1 == TYPE_BUG || type2 == TYPE_BUG) {
                ballMod = 30;
            }
            break;

        case ITEM_DIVE_BALL:
            if (BattleSystem_GetTerrain(battleSys) == TERRAIN_WATER) {
                ballMod = 35;
            }
            break;

        case ITEM_NEST_BALL:
            if (battleCtx->battleMons[battleCtx->defender].level < 40) {
                ballMod = 40 - battleCtx->battleMons[battleCtx->defender].level;

                if (ballMod < 10) {
                    ballMod = 10;
                }
            }
            break;

        case ITEM_REPEAT_BALL:
            if (BattleSystem_HasCaughtSpecies(battleSys, battleCtx->battleMons[battleCtx->defender].species) == TRUE) {
                ballMod = 30;
            }
            break;

        case ITEM_TIMER_BALL:
            ballMod = 10 + battleCtx->totalTurns;
            if (ballMod > 40) {
                ballMod = 40;
            }
            break;

        case ITEM_DUSK_BALL:
            if (BattleSystem_GetTime(battleSys) == TIMEOFDAY_NIGHT
                || BattleSystem_GetTime(battleSys) == TIMEOFDAY_LATE_NIGHT
                || BattleSystem_GetTerrain(battleSys) == TERRAIN_CAVE) {
                ballMod = 35;
            }
            break;

        case ITEM_QUICK_BALL:
            if (battleCtx->totalTurns < 1) {
                ballMod = 40;
            }
            break;
        }
    } else {
        ballMod = ov11_0225DC28[battleCtx->msgItemTemp - ITEM_ULTRA_BALL];
    }

    u32 catchRate = (speciesMod * ballMod / 10)
        * (battleCtx->battleMons[battleCtx->defender].maxHP * 3 - battleCtx->battleMons[battleCtx->defender].curHP * 2)
        / (battleCtx->battleMons[battleCtx->defender].maxHP * 3);

    if (battleCtx->battleMons[battleCtx->defender].status & (MON_CONDITION_SLEEP | MON_CONDITION_FREEZE)) {
        catchRate *= 2;
    }

    if (battleCtx->battleMons[battleCtx->defender].status & (MON_CONDITION_POISON | MON_CONDITION_BURN | MON_CONDITION_PARALYSIS | MON_CONDITION_TOXIC)) {
        catchRate = catchRate * 15 / 10;
    }

    int shakes;
    if (catchRate >= 255) {
        shakes = 4;
    } else {
        u32 sqrtRate = (0xFF << 16) / catchRate;
        CP_SetSqrt32(sqrtRate);
        CP_WaitSqrt();

        sqrtRate = CP_GetSqrtResult32();
        CP_SetSqrt32(sqrtRate);
        CP_WaitSqrt();

        catchRate = CP_GetSqrtResult32();
        catchRate = (0xFFFF << 4) / catchRate;

        for (shakes = 0; shakes < 4; shakes++) {
            if (LCRNG_Next() >= catchRate) {
                break;
            }
        }

        if (battleCtx->msgItemTemp == ITEM_MASTER_BALL) {
            shakes = 4;
        }
    }

    return shakes;
}

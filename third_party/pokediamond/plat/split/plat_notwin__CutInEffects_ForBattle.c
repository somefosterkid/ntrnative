/* CutInEffects_ForBattle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/battle.h"
#include "field_battle_data_transfer.h"
#include "generated/battle_terrains.h"
#include "global/assert.h"
#include "inlines.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"
#include "unk_02054884.h"
#include "dp_mon_data.h"

u32 CutInEffects_ForBattle(const FieldBattleDTO *param0)
{
    int v0;
    int v1;
    int v2;
    Pokemon *v3;
    Pokemon *v4;
    int v5, v6;

    if (param0->battleType & BATTLE_TYPE_TRAINER) {
        v2 = 1;
    } else if ((param0->battleType & BATTLE_TYPE_SPECIAL_WILD)
        || (param0->battleType == BATTLE_TYPE_SINGLES)) {
        v2 = 0;
    } else {
        GF_ASSERT(FALSE);
        v2 = 0;
    }

    v3 = Party_FindFirstEligibleBattler(param0->parties[0]);
    v4 = Party_FindFirstEligibleBattler(param0->parties[1]);
    v5 = Pokemon_GetValue(v3, MON_DATA_LEVEL, NULL);
    v6 = Pokemon_GetValue(v4, MON_DATA_LEVEL, NULL);
    v0 = v6 - v5;

    switch (param0->terrain) {
    case TERRAIN_PLAIN:
    case TERRAIN_SAND:
    case TERRAIN_GRASS:
    case TERRAIN_PUDDLE:
    case TERRAIN_MOUNTAIN:
    case TERRAIN_SNOW:
    case TERRAIN_ICE:
    case TERRAIN_BUILDING:
    case TERRAIN_GREAT_MARSH:
    case TERRAIN_BRIDGE:
    case 12:
        v1 = 0 * 2;
        break;
    case TERRAIN_WATER:
        v1 = 1 * 2;
        break;
    case TERRAIN_CAVE:
        v1 = 2 * 2;
        break;
    }

    if (v0 > 0) {
        v1++;
    }

    return (v2 * 6) + v1;
}

/* ov06_02244388: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/moves.h"
#include "constants/narc.h"
#include "generated/pokemon_data_params.h"
#include "message.h"
#include "overlay104/frontier_opponents.h"
#include "pokemon.h"
#include "string_gf.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"

#include "overlay104/frontier_opponents.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "message.h"
#include "pokemon.h"
#include "string_gf.h"

void ov06_02244388(FrontierPokemon *frontierMon, Pokemon *mon)
{
    u32 combinedIVs;
    u8 val, maxPP;
    u16 move;
    u32 otID;
    int i;

    Pokemon_Init(mon);

    combinedIVs = frontierMon->combinedIVs & 0x3FFFFFFF;
    Pokemon_InitAndCalcStats(mon, frontierMon->species, 50, combinedIVs, frontierMon->personality);

    val = frontierMon->form;
    Pokemon_SetValue(mon, MON_DATA_FORM, &val);
    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &frontierMon->item);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        move = frontierMon->moves[i];
        Pokemon_SetValue(mon, MON_DATA_MOVE1 + i, &move);

        val = (frontierMon->combinedPPUps >> (i * 2)) & 0x3;
        Pokemon_SetValue(mon, MON_DATA_MOVE1_PP_UPS + i, &val);

        maxPP = Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP + i, NULL);
        Pokemon_SetValue(mon, MON_DATA_MOVE1_PP + i, &maxPP);
    }

    otID = frontierMon->otID;
    Pokemon_SetValue(mon, MON_DATA_OT_ID, &otID);

    val = frontierMon->hpEV;
    Pokemon_SetValue(mon, MON_DATA_HP_EV, &val);

    val = frontierMon->atkEV;
    Pokemon_SetValue(mon, MON_DATA_ATK_EV, &val);

    val = frontierMon->defEV;
    Pokemon_SetValue(mon, MON_DATA_DEF_EV, &val);

    val = frontierMon->speedEV;
    Pokemon_SetValue(mon, MON_DATA_SPEED_EV, &val);

    val = frontierMon->spAtkEV;
    Pokemon_SetValue(mon, MON_DATA_SPATK_EV, &val);

    val = frontierMon->spDefEV;
    Pokemon_SetValue(mon, MON_DATA_SPDEF_EV, &val);

    Pokemon_SetValue(mon, MON_DATA_ABILITY, &frontierMon->ability);
    Pokemon_SetValue(mon, MON_DATA_FRIENDSHIP, &frontierMon->friendship);

    if (frontierMon->setSpeciesAsNickname) {
        MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 362, 4);
        String *speciesName = MessageLoader_GetNewString(msgLoader, frontierMon->species);

        Pokemon_SetValue(mon, MON_DATA_NICKNAME_STRING, speciesName);
        String_Free(speciesName);
        MessageLoader_Free(msgLoader);
    } else {
        Pokemon_SetValue(mon, MON_DATA_NICKNAME, frontierMon->nickname);
    }

    Pokemon_SetValue(mon, MON_DATA_LANGUAGE, &frontierMon->language);
    Pokemon_CalcLevelAndStats(mon);
}

/* Save_CreateRoamerByID: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "generated/pokemon_data_params.h"
#include "generated/species.h"
#include "global/assert.h"
#include "heap.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "special_encounter.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/special_encounter.h"
#include "trainer_info.h"
#include "dp_mon_data.h"

SpecialEncounter *Save_Roamers_Get(SaveData *saveData);
int sub_0202AA38(SpecialEncounter *speEnc);
void MoveRoamerRandom(SpecialEncounter *specialEncounter, const u8 roamerSlot, const int playerPreviousMap);

void Save_CreateRoamerByID(SaveData *saveData, u8 roamer)
{
    SpecialEncounter *speEnc = Save_Roamers_Get(saveData);
    Roamer *newRoamer = SpecialEncounter_GetRoamer(speEnc, roamer);
    TrainerInfo *trainer;
    Pokemon *mon;
    int species;
    u8 level;

    switch (roamer) {
    case 0:
        species = SPECIES_MESPRIT;
        level = 50;
        break;
    case 1:
        species = SPECIES_CRESSELIA;
        level = 50;
        break;
    case 2:
        species = SPECIES_DARKRAI;
        level = 40;
        break;
    default:
        GF_ASSERT(FALSE);
        return;
    }

    Roamer_SetData(newRoamer, ROAMER_DATA_SPECIES, species);
    Roamer_SetData(newRoamer, ROAMER_DATA_LEVEL, level);

    trainer = SaveData_GetTrainerInfo(saveData);
    mon = Pokemon_New(HEAP_ID_FIELD1);
    Pokemon_Init(mon);
    Pokemon_InitWith(mon, species, level, 32, FALSE, 0, 1, TrainerInfo_ID_LowHalf(trainer));
    Roamer_SetData(newRoamer, ROAMER_DATA_STATUS, 0);
    Roamer_SetData(newRoamer, ROAMER_DATA_ACTIVE, 1);
    Roamer_SetData(newRoamer, ROAMER_DATA_IVS, Pokemon_GetValue(mon, MON_DATA_COMBINED_IVS, NULL));
    Roamer_SetData(newRoamer, ROAMER_DATA_PERSONALITY, Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL));
    Roamer_SetData(newRoamer, ROAMER_DATA_CURRENT_HP, Pokemon_GetValue(mon, MON_DATA_MAX_HP, NULL));
    Heap_Free(mon);

    MoveRoamerRandom(speEnc, roamer, sub_0202AA38(speEnc));
}

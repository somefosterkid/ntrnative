#include "overlay006/great_marsh_binoculars.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"

#include "field/field_system.h"
#include "overlay006/dual_slot_encounters.h"
#include "overlay006/great_marsh_daily_encounters.h"
#include "overlay006/wild_encounters.h"

#include "field_system.h"
#include "great_marsh_lookout.h"
#include "heap.h"
#include "inlines.h"
#include "location.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "narc.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "special_encounter.h"

int GreatMarshBinoculars_GetMonSpecies(FieldSystem *fieldSystem)
{
    int encounterTable[MAX_GRASS_ENCOUNTERS];

    WildEncounters *encounterData = MapHeaderData_GetWildEncounters(fieldSystem);

    for (u8 i = 0; i < MAX_GRASS_ENCOUNTERS; i++) {
        encounterTable[i] = encounterData->grassEncounters.encounters[i].species;
    }

    BOOL natDexObtained = Pokedex_IsNationalDexObtained(SaveData_GetPokedex(FieldSystem_GetSaveData(fieldSystem)));

    ReplaceGreatMarshDailyEncounters(SpecialEncounter_GetDailyMon(SaveData_GetSpecialEncounters(fieldSystem->saveData), DAILY_MARSH), natDexObtained, fieldSystem->location->mapHeaderID, &encounterTable[6], &encounterTable[7]);
    WildEncounters_ReplaceTimedEncounters(encounterData, &encounterTable[2], &encounterTable[3]);
    WildEncounters_ReplaceDualSlotEncounters(encounterData, natDexObtained, &encounterTable[8], &encounterTable[9]);

    return encounterTable[LCRNG_RandMod(MAX_GRASS_ENCOUNTERS)];
}

GreatMarshBinoculars *GreatMarshBinoculars_InitData(const enum HeapID heapID, FieldSystem *fieldSystem);

void GreatMarshBinoculars_FreeData(GreatMarshBinoculars *data);

void GreatMarshBinoculars_SetNextLocationWithCoords(const u8 cycleNum, GreatMarshBinoculars *binocularsData);

Location *GreatMarshBinoculars_GetLocation(GreatMarshBinoculars *binocData);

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

int GreatMarshBinoculars_GetMonSpecies(FieldSystem *fieldSystem);

GreatMarshBinoculars *GreatMarshBinoculars_InitData(const enum HeapID heapID, FieldSystem *fieldSystem)
{
    u8 i;
    GreatMarshBinoculars *binocularsData = Heap_AllocAtEnd(heapID, sizeof(GreatMarshBinoculars));
    binocularsData->fieldSystem = fieldSystem;

    u8 randIndex;
    BinocularCoords *coordData = NARC_AllocAtEndAndReadWholeMemberByIndexPair(NARC_INDEX_ARC__ENCDATA_EX, 11, HEAP_ID_FIELD1);

    for (i = 0; i < BINOCULARS_CYCLE_COUNT; i++) {
        randIndex = LCRNG_RandMod(36);
        binocularsData->coordsList[i].x = coordData[randIndex].x;
        binocularsData->coordsList[i].z = coordData[randIndex].z;
    }

    binocularsData->coordsList[BINOCULARS_CYCLE_COUNT].x = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    binocularsData->coordsList[BINOCULARS_CYCLE_COUNT].z = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
    binocularsData->lookoutMapHeaderID = fieldSystem->location->mapHeaderID;
    Heap_Free(coordData);

    return binocularsData;
}

void GreatMarshBinoculars_FreeData(GreatMarshBinoculars *data);

void GreatMarshBinoculars_SetNextLocationWithCoords(const u8 cycleNum, GreatMarshBinoculars *binocularsData);

Location *GreatMarshBinoculars_GetLocation(GreatMarshBinoculars *binocData);

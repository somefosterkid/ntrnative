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

GreatMarshBinoculars *GreatMarshBinoculars_InitData(const enum HeapID heapID, FieldSystem *fieldSystem);

void GreatMarshBinoculars_FreeData(GreatMarshBinoculars *data);

void GreatMarshBinoculars_SetNextLocationWithCoords(const u8 cycleNum, GreatMarshBinoculars *binocularsData)
{
    enum MapHeaderID nextMapHeaderID;
    int nextX, nextZ;

    if (cycleNum == 0) {
        int v3 = 240; // member number for NARC_INDEX_FIELDDATA__MAPMATRIX__MAP_MATRIX. Not sure what it represents exactly.
        nextX = binocularsData->coordsList[cycleNum].x / 32;
        nextZ = binocularsData->coordsList[cycleNum].z / 32;
        nextMapHeaderID = MapMatrixData_GetMapHeaderIDAtCoords(v3, nextX, nextZ);
    } else if (cycleNum == BINOCULARS_CYCLE_COUNT) {
        nextMapHeaderID = binocularsData->lookoutMapHeaderID;
    } else {
        nextX = binocularsData->coordsList[cycleNum].x / 32;
        nextZ = binocularsData->coordsList[cycleNum].z / 32;
        nextMapHeaderID = MapMatrix_GetMapHeaderIDAtCoords(binocularsData->fieldSystem->mapMatrix, nextX, nextZ);
    }

    Location_Set(&binocularsData->viewLocation, nextMapHeaderID, -1, binocularsData->coordsList[cycleNum].x, binocularsData->coordsList[cycleNum].z, 0);
}

Location *GreatMarshBinoculars_GetLocation(GreatMarshBinoculars *binocData);

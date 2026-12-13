#include "map_header_data.h"

#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "constants/heap.h"
#include "constants/versions.h"

#include "field/field_system.h"
#include "overlay006/wild_encounters.h"

#include "heap.h"
#include "map_header.h"
#include "map_object.h"
#include "narc.h"

void MapHeaderData_LoadEvents(MapHeaderData *data, enum MapHeaderID mapHeaderID);
void MapHeaderData_ParseEvents(MapHeaderData *data);
void MapHeaderData_LoadInitScripts(MapHeaderData *data, int headerID);

/* D/P per-game encounter archives (values of include/filesystem.h; the Platinum NARC enum has no D/P ids) */
enum {
    NARC_FIELDDATA_ENCOUNTDATA_D_ENC_DATA = 37,
    NARC_FIELDDATA_ENCOUNTDATA_P_ENC_DATA = 143,
};

void MapHeaderData_LoadWildEncounters(WildEncounters *data, enum MapHeaderID mapHeaderID)
{
    memset(data, 0, sizeof(WildEncounters));
    if (MapHeader_HasWildEncounters(mapHeaderID)) {
#ifdef DIAMOND
        NARC_ReadWholeMemberByIndexPair(data, NARC_FIELDDATA_ENCOUNTDATA_D_ENC_DATA, MapHeader_GetWildEncountersArchiveID(mapHeaderID));
#else
        NARC_ReadWholeMemberByIndexPair(data, NARC_FIELDDATA_ENCOUNTDATA_P_ENC_DATA, MapHeader_GetWildEncountersArchiveID(mapHeaderID));
#endif
    }
}

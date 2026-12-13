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

void MapHeaderData_Init(FieldSystem *fieldSystem, enum HeapID heapID)
{
    GF_ASSERT(fieldSystem->mapHeaderData == NULL);
    fieldSystem->mapHeaderData = Heap_Alloc(heapID, sizeof(MapHeaderData));
}

void MapHeaderData_Free(FieldSystem *fieldSystem)
{
    GF_ASSERT(fieldSystem->mapHeaderData != NULL);
    Heap_Free(fieldSystem->mapHeaderData);
}

void MapHeaderData_Load(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID)
{
    GF_ASSERT(fieldSystem->mapHeaderData != NULL);

    MapHeaderData_LoadEvents(fieldSystem->mapHeaderData, mapHeaderID);
    MapHeaderData_ParseEvents(fieldSystem->mapHeaderData);
    MapHeaderData_LoadWildEncounters(&fieldSystem->mapHeaderData->wildEncounters, mapHeaderID);
    MapHeaderData_LoadInitScripts(fieldSystem->mapHeaderData, mapHeaderID);
}

void MapHeaderData_LoadEvents(MapHeaderData *data, enum MapHeaderID mapHeaderID)
{
    int eventsID = MapHeader_GetEventsArchiveID(mapHeaderID);
    GF_ASSERT(NARC_GetMemberSizeByIndexPair(NARC_INDEX_FIELDDATA__EVENTDATA__ZONE_EVENT, eventsID) < sizeof(data->tmpEventsBuf));
    NARC_ReadWholeMemberByIndexPair(data->tmpEventsBuf, NARC_INDEX_FIELDDATA__EVENTDATA__ZONE_EVENT, eventsID);
}

void sub_0203A418(FieldSystem *fieldSystem);

const BgEvent *MapHeaderData_GetBgEvents(const FieldSystem *fieldSystem);

int MapHeaderData_GetNumBgEvents(const FieldSystem *fieldSystem);

const WarpEvent *MapHeaderData_GetWarpEventByIndex(const FieldSystem *fieldSystem, int index);

int MapHeaderData_GetIndexOfWarpEventAtPos(const FieldSystem *fieldSystem, int x, int z);

int MapHeaderData_GetNumCoordEvents(const FieldSystem *fieldSystem);

const CoordEvent *MapHeaderData_GetCoordEvents(const FieldSystem *fieldSystem);

u32 MapHeaderData_GetNumObjectEvents(const FieldSystem *fieldSystem);

const ObjectEvent *MapHeaderData_GetObjectEvents(const FieldSystem *fieldSystem);

BOOL MapHeaderData_SetObjectEventPos(FieldSystem *fieldSystem, int localID, u16 x, u16 z);

BOOL MapHeaderData_SetObjectEventDir(FieldSystem *fieldSystem, int localID, int dir);

BOOL MapHeaderData_SetObjectEventMovementType(FieldSystem *fieldSystem, int localID, int movementType);

BOOL MapHeaderData_SetWarpEventPos(FieldSystem *fieldSystem, u16 index, u16 x, u16 z);

BOOL MapHeaderData_SetWarpEventDestHeaderID(FieldSystem *fieldSystem, u16 index, u16 destHeaderID);

BOOL MapHeaderData_SetWarpEventDestWarpID(FieldSystem *fieldSystem, u16 index, u16 destWarpID);

BOOL MapHeaderData_SetBgEventPos(FieldSystem *fieldSystem, u16 index, u16 x, u16 z);

#define CONSUME_EVENTS(T, dataTEvents, dataNumTEvents) \
    do {                                               \
        (dataNumTEvents) = *(u32 *)events;             \
        events += sizeof(u32);                         \
        if ((dataNumTEvents) != 0) {                   \
            (dataTEvents) = (const T *)events;         \
        } else {                                       \
            (dataTEvents) = NULL;                      \
        }                                              \
        events += sizeof(T) * (dataNumTEvents);        \
    } while (0)

void MapHeaderData_ParseEvents(MapHeaderData *data);

void MapHeaderData_LoadWildEncounters(WildEncounters *data, enum MapHeaderID mapHeaderID);

const WildEncounters *MapHeaderData_GetWildEncounters(const FieldSystem *fieldSystem);

void MapHeaderData_LoadInitScripts(MapHeaderData *data, int headerID);

const u8 *MapHeaderData_GetInitScriptBytes(const FieldSystem *fieldSystem);

BOOL MapHeaderData_IsPosFreeOfObjectEvents(const FieldSystem *fieldSystem, u16 x, u16 z);

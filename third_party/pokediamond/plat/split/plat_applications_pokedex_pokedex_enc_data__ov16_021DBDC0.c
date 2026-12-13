#include "applications/pokedex/pokedex_enc_data.h"

#include <nitro.h>
#include <string.h>

#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "sprite.h"

enum PokedexEncFileIndex {
    PEFI_DUNGEONMORNING = 4,
    PEFI_DUNGEONDAY = (4 + MAX_SPECIES),
    PEFI_DUNGEONNIGHT = (4 + MAX_SPECIES * 2),
    PEFI_DUNGEONSPECIAL = (4 + MAX_SPECIES * 3),
    PEFI_DUNGEONSPECIALNATDEX = (4 + MAX_SPECIES * 4),
    PEFI_FIELDMORNING = (4 + MAX_SPECIES * 5),
    PEFI_FIELDDAY = (4 + MAX_SPECIES * 6),
    PEFI_FIELDNIGHT = (4 + MAX_SPECIES * 7),
    PEFI_FIELDSPECIAL = (4 + MAX_SPECIES * 8),
    PEFI_FIELDSPECIALNATDEX = (4 + MAX_SPECIES * 9),
};

void PokedexEncData_PopulateEncounterLocations(EncounterLocations *encounterLocations, int species, int encounterCategory, enum HeapID heapID);

void PokedexEncData_FreeEncounterLocations(EncounterLocations *encounterLocations)
{
    GF_ASSERT(encounterLocations);
    GF_ASSERT(encounterLocations->locations);

    Heap_Free(encounterLocations->locations);

    encounterLocations->locations = NULL;
    encounterLocations->numLocations = 0;
}

DungeonCoordinates *PokedexEncData_GetDungeonCoordinates(enum HeapID heapID, int *numDungeons);

FieldCoordinates *PokedexEncData_GetFieldCoordinates(enum HeapID heapID, int *numFields);

void PokedexEncData_LocateFieldOnMap(u8 *pokedexFieldMap, u8 mapHeight, u8 mapWidth, const FieldCoordinates *fieldCoordinates);

u32 PokedexEncData_LocateVisibleFields(u8 *pokedexFieldMap, int mapHeight, int mapWidth, const FieldCoordinates *fieldCoordinatesArray, const EncounterLocations *encounterLocations, const u8 *invisibleFields, u32 numInvisibleFields);

void PokedexEncData_LocateDungeonOnMap(Sprite *cellActor, int xOffset, int yOffset, int xScale, int yScale, const DungeonCoordinates *dungeonCoordinates, int animID, int coronetAnimID);

int PokedexEncData_LocateVisibleDungeons(Sprite **cellActorArray, int initialNumVisibleDungeons, int maxNumDungeons, int xOffset, int yOffset, int xScale, int yScale, const DungeonCoordinates *dungeonCoordinatesArray, const EncounterLocations *encounterLocations, int animID, int coronetAnimID, const u8 *invisibleDungeons, u32 numInvisibleDungeons, u32 *cellActorsModified);

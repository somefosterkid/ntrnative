#ifndef POKEPLATINUM_APPLICATIONS_TOWN_MAP_MAIN_H
#define POKEPLATINUM_APPLICATIONS_TOWN_MAP_MAIN_H

#include "constants/fieldmap.h"

#include "field/field_system_decl.h"

#include "overlay_manager.h"
#include "overworld_map_history.h"

#define NUM_FLY_LOCATIONS       20
#define TOWN_MAP_HISTORY_LENGTH (OVERWORLD_MAP_HISTORY_LENGTH - 1) // Skip the last entry

enum TownMapMode {
    TOWN_MAP_MODE_ITEM = 0,
    TOWN_MAP_MODE_FLY,
    TOWN_MAP_MODE_WALL_MAP,

    NUM_TOWN_MAP_MODES,
};

#include "../../../../layer/town_map_context.h" /* cl5: the one TownMapContext (D/P field alloc 0x140 == Platinum layout) */

void TownMapContext_Init(FieldSystem *fieldSystem, TownMapContext *townMapCtx, enum TownMapMode townMapMode);

BOOL TownMap_Init(ApplicationManager *appMan, int *unused);
BOOL TownMap_Main(ApplicationManager *appMan, int *unused);
BOOL TownMap_Exit(ApplicationManager *appMan, int *unused);

#endif // POKEPLATINUM_APPLICATIONS_TOWN_MAP_MAIN_H

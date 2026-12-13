/* TownMap_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/town_map/defs.h"
#include "applications/town_map/main.h"
#include "constants/heap.h"
#include "heap.h"
#include "overlay_manager.h"
#include "sound.h"

BOOL TownMap_Init(ApplicationManager *appMan, int *unused)
{
    TownMapAppData *appData = NULL;
    TownMapContext *ctx = ApplicationManager_Args(appMan);

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_TOWN_MAP, HEAP_SIZE_TOWN_MAP);

    appData = ApplicationManager_NewData(appMan, sizeof(TownMapAppData), HEAP_ID_TOWN_MAP);
    memset(appData, 0, sizeof(TownMapAppData));
    appData->context = ctx;

    if (ctx->townMapMode < NUM_TOWN_MAP_MODES) {
        appData->mode = ctx->townMapMode;
    } else {
        appData->mode = TOWN_MAP_MODE_ITEM;
    }

    appData->unlockedHiddenLocations = ctx->unlockedHiddenLocations;
    appData->heapID = HEAP_ID_TOWN_MAP;

    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_55, SEQ_NONE, 0);

    return TRUE;
}

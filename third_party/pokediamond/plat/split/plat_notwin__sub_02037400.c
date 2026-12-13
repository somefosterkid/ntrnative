/* sub_02037400: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "constants/heap.h"
#include "field/field_system.h"
#include "field_overworld_state.h"
#include "heap.h"
#include "main.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "overlay_manager.h"
#include "pokedex_memory.h"
#include "pokeradar.h"

FieldSystem *sub_02037400(ApplicationManager *appMan)
{
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_FIELD2, HEAP_SIZE_FIELD2);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_FIELD3, HEAP_SIZE_FIELD3);
    Heap_Create(HEAP_ID_SYSTEM, HEAP_ID_91, HEAP_SIZE_NETWORK_ICON);

    FieldSystem *fieldSystem = ApplicationManager_NewData(appMan, sizeof(FieldSystem), HEAP_ID_FIELD2);
    MI_CpuClear8(fieldSystem, sizeof(FieldSystem));

    fieldSystem->processManager = Heap_Alloc(HEAP_ID_FIELD2, sizeof(FieldProcessManager));
    fieldSystem->processManager->parent = NULL;
    fieldSystem->processManager->child = NULL;
    fieldSystem->processManager->pause = FALSE;
    fieldSystem->processManager->kill = FALSE;
    fieldSystem->saveData = ((ApplicationArgs *)ApplicationManager_Args(appMan))->saveData;
    fieldSystem->task = NULL;
    fieldSystem->location = FieldOverworldState_GetPlayerLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    fieldSystem->mapMatrix = MapMatrix_New();

    MapHeaderData_Init(fieldSystem, HEAP_ID_FIELD2);

    fieldSystem->bagCursor = BagCursor_New(HEAP_ID_FIELD2);

    fieldSystem->chain = RadarChain_Init(HEAP_ID_FIELD2);
    RadarChain_Clear(fieldSystem->chain);

    fieldSystem->unk_B0 = PokedexMemory_New(HEAP_ID_FIELD2);

    return fieldSystem;
}

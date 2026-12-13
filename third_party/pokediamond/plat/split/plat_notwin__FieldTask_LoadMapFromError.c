/* FieldTask_LoadMapFromError: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/graphics.h"
#include "field/field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "journal.h"
#include "location.h"
#include "overlay005/ov5_021E135C.h"
#include "savedata.h"
#include "screen_fade.h"
#include "system_flags.h"
#include "underground.h"
#include "union_room.h"
#include "unk_0205C22C.h"
#include "vars_flags.h"

#include "../notwin/FieldTask_LoadMapFromError.h"

VarsFlags *Save_VarsFlags_Get(SaveData *saveData);
void *TaskManager_GetEnvironment(FieldTask *task);
FieldSystem *TaskManager_GetFieldSystem(FieldTask *task);
int *TaskManager_GetStatePtr(FieldTask *task);
void FieldMapChange_SetNewLocation(FieldSystem *fieldSystem, const Location *nextLocation);
void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem);
void FieldMapChange_UpdateGameData(FieldSystem *fieldSystem, BOOL noWarp);
void FieldMapChange_CreateObjects(FieldSystem *fieldSystem);
void sub_02048C80(FieldSystem *fieldSystem);

BOOL FieldTask_LoadMapFromError(FieldTask *task)
{
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(task);
    MapChangeFromErrorData *errorData = TaskManager_GetEnvironment(task);
    VarsFlags *varsFlags = Save_VarsFlags_Get(fieldSystem->saveData);
    int *state = TaskManager_GetStatePtr(task);

    switch (*state) {
    case 0:
        SetScreenColorBrightness(DS_SCREEN_MAIN, 0);
        SetScreenColorBrightness(DS_SCREEN_SUB, 0);
        Underground_UpdateGiftPenaltyState(fieldSystem->saveData);
        {
            int page = SystemFlag_HandleJournalAcquired(varsFlags, 2);
            fieldSystem->journalEntry = Journal_GetSavedPage(SaveData_GetJournal(fieldSystem->saveData), page);
        }
        (*state)++;
        break;
    case 1:
        FieldMapChange_SetNewLocation(fieldSystem, &errorData->location);
        FieldMapChange_InitTerrainCollisionManager(fieldSystem);
        FieldMapChange_UpdateGameData(fieldSystem, 0);
        FieldMapChange_CreateObjects(fieldSystem);
        sub_02048C80(fieldSystem);
        (*state)++;
        break;
    case 2:
        fieldSystem->unionRoomMan = FieldSystem_InitUnionRoom(fieldSystem);
        fieldSystem->unk_80 = sub_0205C22C(fieldSystem->unionRoomMan);
        FieldTransition_StartMap(task);
        (*state)++;
        break;
    case 3:
        errorData->finishedFlag = FALSE;
        FieldSystem_StartWarpAnimation(fieldSystem, 0, &errorData->finishedFlag);
        (*state)++;
        break;
    case 4:
        if (errorData->finishedFlag) {
            (*state)++;
        }
        break;
    case 5:
        Heap_Free(errorData);
        return TRUE;
    }

    return FALSE;
}

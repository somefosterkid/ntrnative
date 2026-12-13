#include "unk_0204AF24.h"

#include "global.h"

#include "constants/rgb.h"

#include "gx.h"

extern void FieldSystem_FlagNotRunningFieldMap(struct FieldSystem *);
extern u32 IsPaletteFadeFinished(void);
extern void BeginNormalPaletteFade(u32 pattern, u32 typeTop, u32 typeBottom, u16 colour, u32 duration, u32 framesPer, enum HeapID heapID);
extern void FieldSystem_RequestLocationName(struct FieldSystem *);

BOOL sub_0204AF24(struct FieldTask *taskManager) {
    if (!FieldSystem_HasParentProcess(TaskManager_GetFieldSystem(taskManager))) {
        return TRUE;
    }
    return FALSE;
}

void FieldTransition_FinishMap(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    if (!FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }
    FieldSystem_FlagNotRunningFieldMap(fieldSystem);
    TaskManager_Call(taskManager, &sub_0204AF24, NULL);
}

BOOL sub_0204AF6C(struct FieldTask *taskManager) {
    if (sub_020464A4(TaskManager_GetFieldSystem(taskManager))) {
        return TRUE;
    }
    return FALSE;
}

void CallTask_RestoreOverworld(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    if (FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }
    FieldSystem_LoadFieldOverlay(fieldSystem);
    TaskManager_Call(taskManager, &sub_0204AF6C, NULL);
}

BOOL Task_ProcessFade(struct FieldTask *taskManager) {
#pragma unused(taskManager)
    if (IsPaletteFadeFinished()) {
        return TRUE;
    }
    return FALSE;
}

void CallTask_FadeToBlack(struct FieldTask *taskManager) {
    if (!FieldSystem_HasParentProcess(TaskManager_GetFieldSystem(taskManager))) {
        GF_ASSERT(0);
        return;
    }
    BeginNormalPaletteFade(0, 0, 0, RGB_BLACK, 6, 1, HEAP_ID_4); // TODO: find constants for palette fade
    TaskManager_Call(taskManager, Task_ProcessFade, 0);
}

void CallTask_FadeFromBlack(struct FieldTask *taskManager) {
    if (!FieldSystem_HasParentProcess(TaskManager_GetFieldSystem(taskManager))) {
        GF_ASSERT(0);
        return;
    }
    BeginNormalPaletteFade(0, 1, 1, RGB_BLACK, 6, 1, HEAP_ID_4);
    TaskManager_Call(taskManager, Task_ProcessFade, 0);
}

BOOL sub_0204B050(struct FieldTask *taskManager) {
    u32 *r4 = TaskManager_GetStatePtr(taskManager);
    switch (r4[0]) {
    case 0:
        CallTask_FadeToBlack(taskManager);
        r4[0]++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        r4[0]++;
        break;
    case 2:
        return TRUE;
    default:
        break;
    }
    return FALSE;
}

void FieldTransition_FadeOutAndFinishMap(struct FieldTask *taskManager) {
    TaskManager_Call(taskManager, &sub_0204B050, 0);
}

BOOL sub_0204B0A0(struct FieldTask *taskManager) {
    u32 *r4 = TaskManager_GetStatePtr(taskManager);
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    switch (r4[0]) {
    case 0:
        CallTask_RestoreOverworld(taskManager);
        r4[0]++;
        break;
    case 1:
        FieldSystem_RequestLocationName(fieldSystem);
        CallTask_FadeFromBlack(taskManager);
        r4[0]++;
        break;
    case 2:
        return TRUE;
    default:
        break;
    }
    return FALSE;
}

void FieldTransition_StartMapAndFadeIn(struct FieldTask *taskManager) {
    TaskManager_Call(taskManager, &sub_0204B0A0, 0);
}

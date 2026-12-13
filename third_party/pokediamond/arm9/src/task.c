#include "task.h"

#include "global.h"

#include "heap.h"
#include "script.h"

struct FieldTask *Task_New(struct FieldSystem *fieldSystem, TaskFunc taskFunc, void *env) {
    struct FieldTask *taskManager = Heap_AllocAtEnd(HEAP_ID_32, sizeof(struct FieldTask));
    taskManager->prev = NULL;
    taskManager->func = taskFunc;
    taskManager->state = 0;
    taskManager->env = env;
    taskManager->dummy10 = NULL;
    taskManager->dummy14 = NULL;
    taskManager->fieldSys = fieldSystem;
    taskManager->dummy1C = Heap_AllocAtEnd(HEAP_ID_32, 4);
    return taskManager;
}

void FieldSystem_CreateTask(struct FieldSystem *fieldSystem, TaskFunc taskFunc, void *env) {
    GF_ASSERT(fieldSystem->task == NULL);
    fieldSystem->task = Task_New(fieldSystem, taskFunc, env);
}

void TaskManager_Jump(struct FieldTask *taskManager, TaskFunc taskFunc, void *env) {
    taskManager->func = taskFunc;
    taskManager->state = 0;
    taskManager->env = env;
    if (taskManager->dummy14 != NULL || taskManager->dummy14 != NULL) {
        Heap_Free(taskManager->dummy14);
        taskManager->dummy10 = NULL;
        taskManager->dummy14 = NULL;
    }
}

void TaskManager_Call(struct FieldTask *taskManager, TaskFunc taskFunc, void *env) {
    struct FieldTask *taskManager2 = Task_New(taskManager->fieldSys, taskFunc, env);
    taskManager2->prev = taskManager;
    taskManager->fieldSys->task = taskManager2;
}

BOOL FieldTask_Run(struct FieldTask *taskManager) {
    if (taskManager->dummy10 == NULL) {
        return FALSE;
    }
    while (taskManager->dummy10->func(taskManager->dummy10) == TRUE) {
        struct FieldTask *taskManager2 = taskManager->dummy10->prev;
        if (taskManager->dummy10->dummy14 != NULL) {
            Heap_Free(taskManager->dummy10->dummy14);
        }
        Heap_Free(taskManager->dummy10->dummy1C);
        Heap_Free(taskManager->dummy10);
        taskManager->dummy10 = taskManager2;
        if (taskManager2 == NULL) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL sub_0204646C(struct FieldTask *taskManager) {
    return taskManager->dummy10 != NULL;
}

BOOL FieldSystem_ApplicationIsRunning(struct FieldSystem *fieldSystem) {
    return FieldSystem_HasParentProcess(fieldSystem) || FieldSystem_HasChildProcess(fieldSystem);
}

void FieldSystem_LoadFieldOverlay(FieldSystem *fieldSystem) {
    FieldSystem_LoadFieldOverlayInternal(fieldSystem);
}

BOOL sub_020464A4(void *r0) {
    return FieldSystem_IsRunningFieldMapInner(r0) != FALSE;
}

BOOL sub_020464B8(struct FieldTask *taskManager) {
    struct FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    struct FieldTaskOverlayEnv *r4_2 = TaskManager_GetEnvironment(taskManager);
    switch (r4_2->state) {
    case 0:
        FieldSystem_StartChildProcess(fieldSystem, r4_2->template, r4_2->arg);
        r4_2->state++;
        break;
    case 1:
        if (!FieldSystem_ApplicationIsRunning(fieldSystem)) {
            Heap_Free(r4_2);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void FieldTask_RunApplication(struct FieldTask *taskManager, struct OverlayManagerTemplate *r5, void *r4) {
    struct FieldTaskOverlayEnv *r2 = Heap_AllocAtEnd(HEAP_ID_32, sizeof(struct FieldTaskOverlayEnv));
    r2->state = 0;
    r2->template = r5;
    r2->arg = r4;
    TaskManager_Call(taskManager, sub_020464B8, r2);
}

struct FieldSystem *TaskManager_GetFieldSystem(struct FieldTask *taskManager) {
    return taskManager->fieldSys;
}

void *TaskManager_GetEnvironment(struct FieldTask *taskManager) {
    return taskManager->env;
}

u32 *TaskManager_GetStatePtr(struct FieldTask *taskManager) {
    return &taskManager->state;
}

u32 sub_02046534(struct FieldTask *taskManager) {
    return *taskManager->dummy1C;
}

#ifndef POKEDIAMOND_TASK_H
#define POKEDIAMOND_TASK_H

#include "field_types_def.h"
#include "main.h"

typedef BOOL (*TaskFunc)(FieldTask *taskManager);

#include "../layer/field_task.h"

extern void FieldSystem_LoadFieldOverlayInternal(FieldSystem *fieldSystem);
extern void FieldSystem_StartChildProcess(FieldSystem *, struct OverlayManagerTemplate *, void *);
extern BOOL FieldSystem_IsRunningFieldMapInner(void *);
extern BOOL FieldSystem_HasParentProcess(FieldSystem *fieldSystem);
extern BOOL FieldSystem_HasChildProcess(FieldSystem *fieldSystem);

struct FieldTask *Task_New(FieldSystem *fieldSystem, TaskFunc taskFunc, void *env);
void FieldSystem_CreateTask(FieldSystem *fieldSystem, TaskFunc taskFunc, void *env);
void TaskManager_Jump(struct FieldTask *taskManager, TaskFunc taskFunc, void *env);
void TaskManager_Call(struct FieldTask *taskManager, TaskFunc taskFunc, void *env);
BOOL FieldTask_Run(struct FieldTask *taskManager);
BOOL sub_0204646C(struct FieldTask *taskManager);
BOOL FieldSystem_ApplicationIsRunning(FieldSystem *fieldSystem);
void FieldSystem_LoadFieldOverlay(FieldSystem *fieldSystem);
BOOL sub_020464A4(void *r0);
BOOL sub_020464B8(struct FieldTask *taskManager);
struct FieldTaskOverlayEnv {
    u32 state;
    struct OverlayManagerTemplate *template;
    void *arg;
};

void FieldTask_RunApplication(struct FieldTask *taskManager, struct OverlayManagerTemplate *r5, void *r4);
void *TaskManager_GetEnvironment(struct FieldTask *taskManager);
u32 *TaskManager_GetStatePtr(struct FieldTask *taskManager);
u32 sub_02046534(struct FieldTask *taskManager);
FieldSystem *TaskManager_GetFieldSystem(struct FieldTask *taskManager);

#endif // POKEDIAMOND_TASK_H

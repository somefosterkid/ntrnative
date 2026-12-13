#include "overworld_anim_manager.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

SysTask *OverworldAnimManager_StartTickSysTask(OverworldAnimManager *manager, int priority);
void OverworldAnimManager_Tick(SysTask *sysTask, void *sysTaskParam);
OverworldAnimManagerList *OverworldAnimManagerList_Alloc(enum HeapID heapID);
void OverworldAnimManagerList_FreeSelf(OverworldAnimManagerList *managerList);
OverworldAnimManager *OverworldAnimManager_AllocMultiple(enum HeapID heapID, int count);
void OverworldAnimManagerList_FreeManagers(OverworldAnimManagerList *managerList);
void OverworldAnimManager_Reset(OverworldAnimManager *manager);
int OverworldAnimManagerList_GetManagerCount(const OverworldAnimManagerList *managerList);
OverworldAnimManager *OverworldAnimManagerList_GetManagers(const OverworldAnimManagerList *managerList);
void OverworldAnimManager_SetActive(OverworldAnimManager *manager);
static void OverworldAnimManager_SetFlags(OverworldAnimManager *manager, u32 mask);
static u32 OverworldAnimManager_GetFlags(OverworldAnimManager *manager, u32 mask);
void OverworldAnimManager_SetUserInt(OverworldAnimManager *manager, int userInt);
void OverworldAnimManager_SetUserData(OverworldAnimManager *manager, const void *userData);
void OverworldAnimManager_SetTickSysTask(OverworldAnimManager *manager, SysTask *sysTask);
SysTask *OverworldAnimManager_GetTickSysTask(OverworldAnimManager *manager);
void OverworldAnimManager_SetList(OverworldAnimManager *manager, const OverworldAnimManagerList *managerList);

OverworldAnimManagerList *OverworldAnimManagerList_New(enum HeapID heapID, int managerCount);

void OverworldAnimManagerList_Free(OverworldAnimManagerList *managerList);

void OverworldAnimManagerList_FinishAndFree(OverworldAnimManagerList *managerList);

OverworldAnimManager *OverworldAnimManagerList_InitManagerEx(OverworldAnimManagerList *managerList, const OverworldAnimManagerExtendedFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority);

OverworldAnimManager *OverworldAnimManagerList_InitManager(OverworldAnimManagerList *managerList, const OverworldAnimManagerFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority)
{
    OverworldAnimManagerExtendedFuncs funcsEx;
    funcsEx.baseFuncs = *funcs;
    funcsEx.unused1Func = OverworldAnimManager_DummyUnused1Func;
    funcsEx.unused2Func = OverworldAnimManager_DummyUnused2Func;

    return OverworldAnimManagerList_InitManagerEx(managerList, &funcsEx, initialPos, userInt, userData, sysTaskPriority);
}

void OverworldAnimManager_Finish(OverworldAnimManager *manager)
{
    GF_ASSERT(manager != NULL);

    if (!OverworldAnimManager_IsActive(manager)) {
        return;
    }

    OverworldAnimManager_CallExitFunc(manager);

    OverworldAnimManagerList *managerList = manager->list;
    managerList->activeCount--;

    SysTask *tickSysTask = OverworldAnimManager_GetTickSysTask(manager);

    if (tickSysTask != NULL) {
        SysTask_Done(tickSysTask);
    }

    OverworldAnimManager_Reset(manager);
}

void OverworldAnimManagerList_Finish(OverworldAnimManagerList *managerList);

void OverworldAnimManagerList_Render(OverworldAnimManagerList *managerList);

SysTask *OverworldAnimManager_StartTickSysTask(OverworldAnimManager *manager, int priority);

void OverworldAnimManager_Tick(SysTask *sysTask, void *sysTaskParam);

OverworldAnimManagerList *OverworldAnimManagerList_Alloc(enum HeapID heapID);

void OverworldAnimManagerList_FreeSelf(OverworldAnimManagerList *managerList);

OverworldAnimManager *OverworldAnimManager_AllocMultiple(enum HeapID heapID, int count);

void OverworldAnimManagerList_FreeManagers(OverworldAnimManagerList *managerList);

void OverworldAnimManager_Reset(OverworldAnimManager *manager);

int OverworldAnimManagerList_GetManagerCount(const OverworldAnimManagerList *managerList);

OverworldAnimManager *OverworldAnimManagerList_GetManagers(const OverworldAnimManagerList *managerList);

BOOL OverworldAnimManager_IsActive(const OverworldAnimManager *manager);

void OverworldAnimManager_SetActive(OverworldAnimManager *manager);

void OverworldAnimManager_SetFlags(OverworldAnimManager *manager, u32 mask);

u32 OverworldAnimManager_GetFlags(OverworldAnimManager *manager, u32 mask);

void OverworldAnimManager_SetInitFunc(OverworldAnimManager *manager, OverworldAnimManager_InitFunc initFunc);

int OverworldAnimManager_CallInitFunc(OverworldAnimManager *manager);

void OverworldAnimManager_SetTickFunc(OverworldAnimManager *manager, OverworldAnimManager_TickFunc tickFunc);

void OverworldAnimManager_CallTickFunc(OverworldAnimManager *manager);

void OverworldAnimManager_SetRenderFunc(OverworldAnimManager *manager, OverworldAnimManager_RenderFunc renderFunc);

void OverworldAnimManager_CallRenderFunc(OverworldAnimManager *manager);

void OverworldAnimManager_SetExitFunc(OverworldAnimManager *manager, OverworldAnimManager_ExitFunc exitFunc);

void OverworldAnimManager_CallExitFunc(OverworldAnimManager *manager);

void OverworldAnimManager_SetUnused1Func(OverworldAnimManager *manager, OverworldAnimManager_Unused1Func unused1Func);

void OverworldAnimManager_SetUnused2Func(OverworldAnimManager *manager, OverworldAnimManager_Unused2Func unused2Func);

void *OverworldAnimManager_GetFuncsContext(OverworldAnimManager *manager);

void OverworldAnimManager_ResetFuncsContext(OverworldAnimManager *manager, int ctxSize);

void OverworldAnimManager_SetUserInt(OverworldAnimManager *manager, int userInt);

int OverworldAnimManager_GetUserInt(const OverworldAnimManager *manager);

void OverworldAnimManager_SetUserData(OverworldAnimManager *manager, const void *userData);

const void *OverworldAnimManager_GetUserData(const OverworldAnimManager *manager);

void OverworldAnimManager_SetDistWorldGhostPropKind(OverworldAnimManager *manager, int kind);

int OverworldAnimManager_GetDistWorldGhostPropKind(const OverworldAnimManager *manager);

void OverworldAnimManager_SetTickSysTask(OverworldAnimManager *manager, SysTask *sysTask);

SysTask *OverworldAnimManager_GetTickSysTask(OverworldAnimManager *manager);

void OverworldAnimManager_SetList(OverworldAnimManager *manager, const OverworldAnimManagerList *managerList);

void OverworldAnimManager_SetPosition(OverworldAnimManager *manager, const VecFx32 *position);

void OverworldAnimManager_GetPosition(OverworldAnimManager *manager, VecFx32 *position);

BOOL OverworldAnimManager_DummyInitFunc(OverworldAnimManager *manager, void *ctx);

void OverworldAnimManager_DummyTickFunc(OverworldAnimManager *manager, void *ctx);

void OverworldAnimManager_DummyRenderFunc(OverworldAnimManager *manager, void *ctx);

void OverworldAnimManager_DummyExitFunc(OverworldAnimManager *manager, void *ctx);

void OverworldAnimManager_DummyUnused1Func(OverworldAnimManager *manager, void *ctx);

void OverworldAnimManager_DummyUnused2Func(OverworldAnimManager *manager, void *ctx);

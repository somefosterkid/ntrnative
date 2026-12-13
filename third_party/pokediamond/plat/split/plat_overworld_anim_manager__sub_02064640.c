#include "overworld_anim_manager.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

static SysTask *OverworldAnimManager_StartTickSysTask(OverworldAnimManager *manager, int priority);
static void OverworldAnimManager_Tick(SysTask *sysTask, void *sysTaskParam);
static OverworldAnimManagerList *OverworldAnimManagerList_Alloc(enum HeapID heapID);
static void OverworldAnimManagerList_FreeSelf(OverworldAnimManagerList *managerList);
static OverworldAnimManager *OverworldAnimManager_AllocMultiple(enum HeapID heapID, int count);
static void OverworldAnimManagerList_FreeManagers(OverworldAnimManagerList *managerList);
void OverworldAnimManager_Reset(OverworldAnimManager *manager);
static int OverworldAnimManagerList_GetManagerCount(const OverworldAnimManagerList *managerList);
static OverworldAnimManager *OverworldAnimManagerList_GetManagers(const OverworldAnimManagerList *managerList);
static void OverworldAnimManager_SetActive(OverworldAnimManager *manager);
static void OverworldAnimManager_SetFlags(OverworldAnimManager *manager, u32 mask);
static u32 OverworldAnimManager_GetFlags(OverworldAnimManager *manager, u32 mask);
static void OverworldAnimManager_SetUserInt(OverworldAnimManager *manager, int userInt);
static void OverworldAnimManager_SetUserData(OverworldAnimManager *manager, const void *userData);
static void OverworldAnimManager_SetTickSysTask(OverworldAnimManager *manager, SysTask *sysTask);
static SysTask *OverworldAnimManager_GetTickSysTask(OverworldAnimManager *manager);
static void OverworldAnimManager_SetList(OverworldAnimManager *manager, const OverworldAnimManagerList *managerList);

OverworldAnimManagerList *OverworldAnimManagerList_New(enum HeapID heapID, int managerCount);

void OverworldAnimManagerList_Free(OverworldAnimManagerList *managerList);

void OverworldAnimManagerList_FinishAndFree(OverworldAnimManagerList *managerList);

OverworldAnimManager *OverworldAnimManagerList_InitManagerEx(OverworldAnimManagerList *managerList, const OverworldAnimManagerExtendedFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority);

OverworldAnimManager *OverworldAnimManagerList_InitManager(OverworldAnimManagerList *managerList, const OverworldAnimManagerFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority);

void OverworldAnimManager_Finish(OverworldAnimManager *manager);

void OverworldAnimManagerList_Finish(OverworldAnimManagerList *managerList);

void OverworldAnimManagerList_Render(OverworldAnimManagerList *managerList);

SysTask *OverworldAnimManager_StartTickSysTask(OverworldAnimManager *manager, int priority);

void OverworldAnimManager_Tick(SysTask *sysTask, void *sysTaskParam);

OverworldAnimManagerList *OverworldAnimManagerList_Alloc(enum HeapID heapID);

void OverworldAnimManagerList_FreeSelf(OverworldAnimManagerList *managerList);

OverworldAnimManager *OverworldAnimManager_AllocMultiple(enum HeapID heapID, int count);

void OverworldAnimManagerList_FreeManagers(OverworldAnimManagerList *managerList);

void OverworldAnimManager_Reset(OverworldAnimManager *manager)
{
    memset(manager, 0, sizeof(OverworldAnimManager));

    OverworldAnimManager_SetInitFunc(manager, OverworldAnimManager_DummyInitFunc);
    OverworldAnimManager_SetExitFunc(manager, OverworldAnimManager_DummyExitFunc);
    OverworldAnimManager_SetTickFunc(manager, OverworldAnimManager_DummyTickFunc);
    OverworldAnimManager_SetRenderFunc(manager, OverworldAnimManager_DummyRenderFunc);
    OverworldAnimManager_SetUnused1Func(manager, OverworldAnimManager_DummyUnused1Func);
    OverworldAnimManager_SetUnused2Func(manager, OverworldAnimManager_DummyUnused2Func);
}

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

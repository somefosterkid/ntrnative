/* OverworldAnimManagerList_InitManagerEx: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/fx/fx.h"
#include "overworld_anim_manager.h"
#include "spl_emitter.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void SysTask_Destroy(void *task);

int OverworldAnimManagerList_GetManagerCount(const OverworldAnimManagerList *managerList);
OverworldAnimManager *OverworldAnimManagerList_GetManagers(const OverworldAnimManagerList *managerList);
BOOL OverworldAnimManager_IsActive(const OverworldAnimManager *manager);
void OverworldAnimManager_SetActive(OverworldAnimManager *manager);
void OverworldAnimManager_SetUserInt(OverworldAnimManager *manager, int userInt);
void OverworldAnimManager_SetUserData(OverworldAnimManager *manager, const void *userData);
void OverworldAnimManager_SetList(OverworldAnimManager *manager, const OverworldAnimManagerList *managerList);
void OverworldAnimManager_SetInitFunc(OverworldAnimManager *manager, OverworldAnimManager_InitFunc initFunc);
void OverworldAnimManager_SetExitFunc(OverworldAnimManager *manager, OverworldAnimManager_ExitFunc exitFunc);
void OverworldAnimManager_SetTickFunc(OverworldAnimManager *manager, OverworldAnimManager_TickFunc tickFunc);
void OverworldAnimManager_SetRenderFunc(OverworldAnimManager *manager, OverworldAnimManager_RenderFunc renderFunc);
void OverworldAnimManager_SetUnused1Func(OverworldAnimManager *manager, OverworldAnimManager_Unused1Func unused1Func);
void OverworldAnimManager_SetUnused2Func(OverworldAnimManager *manager, OverworldAnimManager_Unused2Func unused2Func);
SysTask *OverworldAnimManager_StartTickSysTask(OverworldAnimManager *manager, int priority);
void OverworldAnimManager_Reset(OverworldAnimManager *manager);
void OverworldAnimManager_SetTickSysTask(OverworldAnimManager *manager, SysTask *sysTask);
int OverworldAnimManager_CallInitFunc(OverworldAnimManager *manager);
void OverworldAnimManager_ResetFuncsContext(OverworldAnimManager *manager, int ctxSize);
void OverworldAnimManager_SetPosition(OverworldAnimManager *manager, const VecFx32 *position);

OverworldAnimManager *OverworldAnimManagerList_InitManagerEx(OverworldAnimManagerList *managerList, const OverworldAnimManagerExtendedFuncs *funcs, const VecFx32 *initialPos, int userInt, const void *userData, int sysTaskPriority)
{
    int i = 0;
    int count = OverworldAnimManagerList_GetManagerCount(managerList);
    OverworldAnimManager *iter = OverworldAnimManagerList_GetManagers(managerList);

    do {
        if (OverworldAnimManager_IsActive(iter)) {
            i++;
            iter++;
        } else {
            break;
        }
    } while (i < count);

    if (i >= count) {
        return NULL;
    }

    OverworldAnimManager_SetActive(iter);
    OverworldAnimManager_SetUserInt(iter, userInt);
    OverworldAnimManager_SetUserData(iter, userData);
    OverworldAnimManager_SetList(iter, managerList);
    OverworldAnimManager_SetPosition(iter, initialPos);
    OverworldAnimManager_ResetFuncsContext(iter, funcs->baseFuncs.ctxSize);
    OverworldAnimManager_SetInitFunc(iter, funcs->baseFuncs.initFunc);
    OverworldAnimManager_SetExitFunc(iter, funcs->baseFuncs.exitFunc);
    OverworldAnimManager_SetTickFunc(iter, funcs->baseFuncs.tickFunc);
    OverworldAnimManager_SetRenderFunc(iter, funcs->baseFuncs.renderFunc);
    OverworldAnimManager_SetUnused1Func(iter, funcs->unused1Func);
    OverworldAnimManager_SetUnused2Func(iter, funcs->unused2Func);

    SysTask *tickSysTask = OverworldAnimManager_StartTickSysTask(iter, sysTaskPriority);

    if (tickSysTask == NULL) {
        OverworldAnimManager_Reset(iter);
        return NULL;
    }

    OverworldAnimManager_SetTickSysTask(iter, tickSysTask);

    if (OverworldAnimManager_CallInitFunc(iter) == FALSE) {
        SysTask_Destroy(tickSysTask);
        OverworldAnimManager_Reset(iter);
        return NULL;
    }

    managerList->activeCount++;
    return iter;
}

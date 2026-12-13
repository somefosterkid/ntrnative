#include "unk_0200CA44.h"

#include "global.h"

#include "main.h"

extern SysTask *SysTaskManager_AddTask(void *queue, SysTaskFunc func, void *data, u32 priority);
extern void SysTask_Delete(SysTask *sysTask);

SysTask *SysTask_CreateOnMainQueue(SysTaskFunc func, void *data, u32 priority) {
    return SysTaskManager_AddTask(gSystem.unk18, func, data, priority);
}

SysTask *SysTask_ExecuteOnVBlank(SysTaskFunc func, void *data, u32 priority) {
    return SysTaskManager_AddTask(gSystem.unk1C, func, data, priority);
}

SysTask *sub_0200CA7C(SysTaskFunc func, void *data, u32 priority) {
    return SysTaskManager_AddTask(gSystem.unk24, func, data, priority);
}

SysTask *sub_0200CA98(SysTaskFunc func, void *data, u32 priority) {
    return SysTaskManager_AddTask(gSystem.unk20, func, data, priority);
}

void SysTask_Destroy(SysTask *sysTask) {
    SysTask_Delete(sysTask);
}

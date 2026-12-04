#include "global.h"

#include "overlay_01_021FC66C.h"
#include "overlay_01_fishing_task.h"
#include "sys_task.h"

s32 ov01_021FC76C(SysTask *task) {
    FishingTask *fishingTask = SysTask_GetData(task);
    return fishingTask->doneFishing;
}

s32 ov01_021FC778(SysTask *task) {
    FishingTask *fishingTask = SysTask_GetData(task);
    return fishingTask->caughtFish;
}

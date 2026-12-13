/* CapsuleGraphics_TaskTick: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_anim/battle_anim_helpers.h"
#include "bg_window.h"
#include "heap.h"
#include "nitro/fs/file.h"
#include "sprite.h"
#include "sys_task_manager.h"

#include "../notwin/ov62_0222E0F8.h"

void SysTask_Destroy(SysTask *task);

void CapsuleGraphics_TaskTick(SysTask *sysTask, void *capsuleSysTask)
{
    UnkStruct_CapsuleGraphics_TaskTick *task = (UnkStruct_CapsuleGraphics_TaskTick *)capsuleSysTask;
    BOOL result = 0;

    for (int i = 0; i < 8; i++) {
        if (task->unk_144[i] == NULL) {
            continue;
        }

        if (PosLerpContext_UpdateAndApplyToSprite(&task->unk_00[i], task->unk_144[i]) == 1) {
            result = 1;
        }
    }

    if (PosLerpContext_Update(&task->unk_00[8]) == 1) {
        result = 1;
        Bg_SetOffset(task->unk_164, 5, 0, task->unk_00[8].x);
        Bg_SetOffset(task->unk_164, 5, 3, task->unk_00[8].y);
    }

    if (result == 0) {
        *(task->unk_16C) = 0;
        Heap_Free(task);
        SysTask_Destroy(sysTask);
    }
}

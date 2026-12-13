/* ov07_02211E60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"

#include "../notwin/overlay_07.h"

void *sub_0201B6C8(SysTask *task);

void ov07_02211E94(SysTask *, void *);

void ov07_02211E60(UnkStruct_ov07_02211E60 *arg0) {
    UnkStruct_ov07_02211E60_1 *temp_r0;

    temp_r0 = sub_0201B6C8(SysTask_StartAndAllocateParam(ov07_02211E94, 0xB84, 0x64U, arg0->unk_24));
    memset(temp_r0, 0, 0xB84U);
    temp_r0->unk_00 = arg0;
    temp_r0->unk_B7F = 0;
}

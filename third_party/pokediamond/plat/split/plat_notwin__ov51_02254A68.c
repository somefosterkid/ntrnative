/* ov51_02254A68: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "save_player.h"
#include "savedata.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "trainer_info.h"

#include "../notwin/ov51_02254A68.h"

void *sub_0201B6C8(SysTask *task);

void ov51_02254840(SysTask *, void *);

void *ov51_02254A68(FieldSystem *arg0) {
    SysTask *temp_r0_2;
    UnkStruct_ov51_02254A68 *temp_r0;

    temp_r0_2 = SysTask_StartAndAllocateParam(ov51_02254840, 0x28C, 4U, HEAP_ID_4);
    temp_r0 = sub_0201B6C8(temp_r0_2);
    temp_r0->unk_0C = arg0;
    temp_r0->unk_14 = arg0->bgConfig;
    temp_r0->unk_04 = arg0->unk_80;
    temp_r0->unk_08 = arg0->unionRoomMan;
    temp_r0->unk_10 = SaveData_GetTrainerInfo(arg0->saveData);
    temp_r0->unk_00 = 0;
    temp_r0->unk_288 = temp_r0_2;
    temp_r0->unk_270 = ((UnkStruct_ov51_02254A68_2 *)arg0->unk_80)->unk_4DC;
    return temp_r0;
}

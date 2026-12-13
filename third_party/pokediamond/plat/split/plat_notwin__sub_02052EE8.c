/* sub_02052EE8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "field/field_system.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "player_avatar.h"
#include "savedata.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "union_room.h"

#include "../notwin/unk_02052EE8.h"

s32 sub_02052F8C(void *);
void sub_02052FC8(SysTask *, void *);
s32 sub_02053618(s32);
extern void *UNK_021C5ABC;

void *sub_02052EE8(UnionRoomManager *arg0) {
    UnkStruct_sub_02052EE8 *temp_r0;

    temp_r0 = Heap_Alloc(0x1FU, 0x4E8U);
    MIi_CpuClearFast(0U, temp_r0, 0x4E8U);
    temp_r0->unk_00 = arg0;
    temp_r0->unk_4E0 = 1;
    temp_r0->unk_04 = SysTask_Start(sub_02052FC8, temp_r0, 0xBU);
    temp_r0->unk_4D4 = UnionRoom_GetFieldSystem(arg0);
    temp_r0->unk_4D8 = SaveData_SaveTable(temp_r0->unk_4D4->saveData, 9);
    temp_r0->unk_08 = (PlayerAvatar *) temp_r0->unk_4D4->playerAvatar;
    Heap_CreateAtEnd(HEAP_ID_FIELD, HEAP_ID_89, 0x2710U);
    temp_r0->unk_4DC = sub_02053618(0x59);
    sub_02052F8C(temp_r0);
    UNK_021C5ABC = temp_r0;
    return temp_r0;
}

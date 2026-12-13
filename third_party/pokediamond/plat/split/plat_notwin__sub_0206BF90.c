/* sub_0206BF90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "heap.h"
#include "inlines.h"
#include "struct_defs/comm_cmd_table.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_02032798.h"

#include "../notwin/unk_0206BF90.h"

void sub_0206C550(SysTask *, void *);
void sub_0206C5DC(SysTask *, void *);
extern CommCmdTable UNK_020F828C;

void sub_0206BF90(void *param0) {
    UnkStruct_sub_0206BF90 *temp_r4;
    UnkStruct_sub_0206BF90_1 *temp_r6;

    temp_r4 = Heap_Alloc(5U, sizeof(UnkStruct_sub_0206BF90));
    temp_r6 = Heap_Alloc(5U, sizeof(UnkStruct_sub_0206BF90_1));
    CommCmd_Init(&UNK_020F828C, 0xC, param0);
    temp_r4->unk_00 = param0;
    temp_r4->unk_04 = 0;
    temp_r6->unk_00 = param0;
    temp_r6->unk_04 = 0;
    BattleSystem_SetLinkServerSenderStates(param0, &temp_r4->unk_04);
    BattleSystem_SetLinkClientReceiverStates(param0, &temp_r6->unk_04);
    SysTask_Start(sub_0206C550, temp_r4, 0U);
    SysTask_Start(sub_0206C5DC, temp_r6, 0U);
}

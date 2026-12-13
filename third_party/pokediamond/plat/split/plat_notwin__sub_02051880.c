/* sub_02051880: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "colored_arrow.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "field/field_system.h"
#include "field_task.h"
#include "heap.h"
#include "message.h"
#include "nitro/mi/memory.h"
#include "party.h"
#include "string_gf.h"
#include "string_template.h"
#include "trainer_info.h"

#include "../notwin/sub_02051880.h"

u32 sub_02051E54(void);
BOOL sub_02051094(FieldTask *task);

void sub_02051880(FieldSystem *arg0, s32 arg1) {
    Party *temp_r0_4;
    u32 temp_r0_3;
    u8 temp_r0_2;
    UnkStruct_sub_02051880 *temp_r0;

    if (arg0->task != NULL) {
        return;
    }
    temp_r0 = Heap_AllocAtEnd(0xBU, 0x8CU);
    MI_CpuFill8(temp_r0, 0U, 0x8CU);
    temp_r0->unk_43 = 5;
    temp_r0->unk_24 = arg0;
    temp_r0->unk_08 = arg1;
    temp_r0->unk_28 = StringTemplate_Default(0xBU);
    temp_r0->unk_2C = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 9U, 0xBU);
    temp_r0->unk_0C = String_Init(0xC8U, 0xBU);
    temp_r0->unk_10 = String_Init(0xC8U, 0xBU);
    Window_Init(&temp_r0->unk_14);
    Window_Init(&temp_r0->unk_54);
    Window_Init(&temp_r0->unk_64);
    temp_r0->unk_78 = ColoredArrow_New(0xBU);
    temp_r0->unk_88 = (u8) CommManager_GetCommType();
    temp_r0->unk_4C = NULL;
    temp_r0->unk_48 = NULL;
    temp_r0->unk_50 = NULL;
    temp_r0->unk_89 = 0;
    temp_r0->unk_86 = CommSys_CurNetId();
    temp_r0->unk_74 = CommInfo_TrainerInfo(1 ^ temp_r0->unk_86);
    temp_r0_2 = temp_r0->unk_88;
    switch (temp_r0_2) {                            /* irregular */
    case 3:
        temp_r0_3 = sub_02051E54();
        temp_r0->unk_4C = Heap_AllocAtEnd(0xBU, temp_r0_3);
        temp_r0->unk_48 = Heap_AllocAtEnd(0xBU, temp_r0_3);
        temp_r0_4 = Party_New(HEAP_ID_FIELD);
        temp_r0->unk_50 = temp_r0_4;
        Party_InitWithCapacity(temp_r0_4, 3);
        temp_r0->unk_44 = 5;
        temp_r0->unk_34 = 0x17;
        break;
    case 4:
        temp_r0->unk_34 = 9;
        break;
    default:
        if (temp_r0->unk_24->battleRegulation != NULL) {
            temp_r0->unk_34 = 9;
        } else {
            temp_r0->unk_34 = 0;
        }
        break;
    }
    FieldSystem_CreateTask(arg0, sub_02051094, temp_r0);
}

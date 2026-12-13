/* sub_020653EC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_system.h"
#include "game_options.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "save_player.h"
#include "savedata.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/unk_020653EC.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

void sub_020654B0(SysTask *, void *);
s32 sub_02066010(void *, s32, s32);
s32 sub_02066070(void *, SaveData *, s32);
s32 sub_02066270(void *);

void sub_020653EC(void *arg0, s32 arg1) {
    SaveData *temp_r0_2;
    UnkStruct_sub_020653EC *temp_r0;

    Heap_Create(HEAP_ID_MAIN, HEAP_ID_43, 0x5000U);
    temp_r0 = Heap_Alloc(0x2BU, sizeof(UnkStruct_sub_020653EC));
    MI_CpuFill8(temp_r0, 0U, sizeof(UnkStruct_sub_020653EC));
    temp_r0->unk_04 = arg1;
    temp_r0_2 = FieldSystem_GetSaveData(arg0);
    temp_r0->unk_16C = arg0;
    temp_r0->unk_00 = 0x2B;
    temp_r0->unk_19 = 0;
    temp_r0->unk_1A = 0xFF;
    temp_r0->unk_16 = Options_TextFrameDelay(Save_PlayerData_GetOptionsAddr(temp_r0_2));
    temp_r0->unk_14 = (s16) Options_Frame(Save_PlayerData_GetOptionsAddr(temp_r0_2));
    sub_02066010(temp_r0->unk_1C, 0x14, temp_r0->unk_00);
    sub_02066070(temp_r0, temp_r0_2, temp_r0->unk_00);
    sub_02066270(temp_r0);
    temp_r0->unk_08 = SysTask_Start(sub_020654B0, temp_r0, 0U);
}

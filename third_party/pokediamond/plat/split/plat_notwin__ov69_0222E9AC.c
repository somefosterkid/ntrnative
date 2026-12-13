/* ov69_0222E9AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "generated/pokemon_data_params.h"
#include "message.h"
#include "pokemon.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pokemon.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov69_0222E9AC.h"
#include "dpcall/BufferBoxMonOTName.h"

void SysTask_Destroy(void *task);

s32 HOF_MonGetMetLocationString(void *);
s32 HOF_MonGetUIStrings(void *);
s32 HallOfFameTask_FinishAfterVBlank(void *);
s32 ov69_0222E89C(void *, s32);

void ov69_0222E9AC(SysTask *task, UnkStruct_ov69_0222E9AC *data) {
    s32 temp_r0;
    u32 temp_r0_2;

    temp_r0 = data->unk_30;
    if (temp_r0 != 0) {
        data->unk_30 = (s32) (temp_r0 - 1);
        return;
    }
    temp_r0_2 = data->unk_34;
    switch (temp_r0_2) {
    case 0:
        MessageLoader_GetString(data->unk_20, 0U, data->unk_1C);
        ov69_0222E89C(data, 0x18);
        Window_LoadTiles(data->unk_10);
        data->unk_30 = 0x14;
        data->unk_34 = (u32) (data->unk_34 + 1);
        return;
    case 1:
        Pokemon_GetValue(data->unk_24, MON_DATA_NICKNAME_AND_FLAG, data->unk_1C);
        ov69_0222E89C(data, 0x48);
        HOF_MonGetUIStrings(data);
        ov69_0222E89C(data, 0x58);
        Window_LoadTiles(data->unk_10);
        data->unk_30 = 0x14;
        data->unk_34 = (u32) (data->unk_34 + 1);
        return;
    case 2:
        BufferBoxMonOTName(data->unk_14, 0U, Pokemon_GetBoxPokemon(data->unk_24));
        MessageLoader_GetString(data->unk_20, 4U, data->unk_18);
        StringTemplate_Format(data->unk_14, data->unk_1C, data->unk_18);
        ov69_0222E89C(data, 0x78);
        HOF_MonGetMetLocationString(data);
        ov69_0222E89C(data, 0x88);
        Window_LoadTiles(data->unk_10);
        data->unk_34 = (u32) (data->unk_34 + 1);
        return;
    case 3:
        HallOfFameTask_FinishAfterVBlank(data);
        SysTask_Destroy(task);
        /* fallthrough */
    default:
        return;
    }
}

#include <nitro.h>
#include "generated/pokemon_data_params.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_0223ABD4.h"

void SysTask_Destroy(void *task);

u8 Pokemon_DPSpriteYOffset(struct Pokemon *mon, u8 face);
void sub_02069FB0(void *chatotCry, u32 param1, u16 species, s32 param3, s32 volume, u32 param5, enum HeapID heapID);
void ov22_0225B074(UnkStruct_ov22_0225B1BC *param0, BOOL param1);
void ov22_0225B0EC(UnkStruct_ov22_0225B1BC *param0, fx32 param1, fx32 param2, fx32 param3);
void ov22_0225B158(UnkStruct_ov22_0225B1BC *param0, int param1, int param2, int param3);

/* Platinum ov17_02248AA4 (D/P: cry without form) */
void ov12_0223ABD4(SysTask *param0, void *param1)
{
    UnkStruct_ov12_0223ABD4 *v0 = param1;
    s32 v1;

    v1 = Pokemon_DPSpriteYOffset(v0->unk_00->unk_0C->unk_00[v0->contestantID], 2);

    switch (v0->unk_0C) {
    case 0: {
        v0->unk_04 = 0;
        v0->unk_08 = 0;
        ov22_0225B0EC(v0->unk_00->unk_F20[v0->contestantID].unk_00, 0, 0, FX32_ONE);

        v0->unk_00->unk_F20[v0->contestantID].unk_04 = 128;
        v0->unk_00->unk_F20[v0->contestantID].unk_08 = (96 - 32) + 80 / 2;
        ov22_0225B074(v0->unk_00->unk_F20[v0->contestantID].unk_00, 1);
    }
        v0->unk_0C++;
    case 1:
        v0->unk_04 += (FX32_ONE / (0x100 / 0x20));
        v0->unk_08 += (FX32_ONE / (0x100 / 0x20));

        if (v0->unk_04 >= FX32_ONE) {
            v0->unk_04 = FX32_ONE;
            v0->unk_08 = FX32_ONE;
        }

        ov22_0225B0EC(v0->unk_00->unk_F20[v0->contestantID].unk_00, v0->unk_04, v0->unk_08, FX32_ONE);
        ov22_0225B158(v0->unk_00->unk_F20[v0->contestantID].unk_00, v0->unk_00->unk_F20[v0->contestantID].unk_04, v0->unk_00->unk_F20[v0->contestantID].unk_08, v1);

        if (v0->unk_04 >= FX32_ONE) {
            s32 species = Pokemon_GetValue(v0->unk_00->unk_0C->unk_00[v0->contestantID], MON_DATA_SPECIES, NULL);
            sub_02069FB0(v0->unk_00->unk_00->chatotCry[v0->contestantID], 0, species, 0, 127, 0, HEAP_ID_22);
            v0->unk_0C++;
        }
        break;
    default:
        v0->unk_0D = 1;
        SysTask_Destroy(param0);
        return;
    }
}

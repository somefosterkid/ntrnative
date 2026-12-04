#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "overlay_96_text_list.h"

Ov96TextEntry *ov96_021E9370(Ov96TextList *list, u32 idx);

void *ov96_021E94EC(void *, u32);

void ov96_021E7658(PokeathlonCourseData *arg0, s32 arg1);

void ov96_021E7658(PokeathlonCourseData *arg0, s32 arg1) {
    s32 sp0;
    u8 temp_r7;
    u8 var_r4;
    u8 var_r4_2;
    Ov96TextEntry *new_var;
    Ov96TextEntry *temp_r0;
    Ov96TextEntry *temp_r0_2;
    sp0 = arg1;
    temp_r7 = (u8)ov96_021E5F24(arg0);
    var_r4 = 0;
    do {
        temp_r0 = ov96_021E9370(arg0->graphicsSystem, var_r4);
        arg0->laneRecord.unk_08[var_r4][sp0] = temp_r0->score;
        arg0->laneRecord.unk_28[var_r4][sp0] = (s16)temp_r0->value;
        var_r4 += 1;
    } while (((u32)var_r4) < 4U);
    var_r4_2 = 0;
loop_3:
    temp_r0_2 = ov96_021E94EC(arg0->graphicsSystem, var_r4_2);

    if (temp_r0_2->unk_00 != temp_r7) {
        var_r4_2 += 1;
        if (((u32)var_r4_2) < 4U) {
            goto loop_3;
        }
    }
    if (var_r4_2 == 4) {
        GF_AssertFail();
        return;
    }
    if (temp_r0_2->rank == 0) {
        arg0->laneRecord.unk_48[sp0] = 1;
        arg0->laneRecord.unk_4C[sp0] = 0;
        return;
    }
    arg0->laneRecord.unk_48[sp0] = 0;
    new_var = ov96_021E94EC(arg0->graphicsSystem, 3U);
    if (new_var->rank == temp_r0_2->rank) {
        arg0->laneRecord.unk_4C[sp0] = 1;
        return;
    }
    arg0->laneRecord.unk_4C[sp0] = 0;
}

#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "overlay_96_ov96_mon_icon_work.h"
#include "overlay_96_ov96_rower_ai.h"
#include "overlay_96_ov96_rower_work.h"

extern WindowTemplate ov96_0221C760;

extern WindowTemplate ov96_0221C768;

void ov96_02200DF8(Ov96MonIconWork *work) {
    AddWindow(work->bgConfig, &work->windows[0], &ov96_0221C760);
    AddWindow(work->bgConfig, &work->windows[1], &ov96_0221C768);
    BG_FillCharDataRange(work->bgConfig, GF_BG_LYR_SUB_2_F, 0U, 1U, 0U);
    LoadFontPal0(GF_PAL_LOCATION_SUB_BG, GF_PAL_SLOT_15_OFFSET, work->heapID);
}

Ov96RowerAi *ov96_02200E3C(enum HeapID param_1, s8 param_2);

Ov96RowerAi *ov96_02200E3C(enum HeapID param_1, s8 param_2) {
    Ov96RowerAi *dest;

    dest = Heap_Alloc(param_1, sizeof(Ov96RowerAi));
    MI_CpuFill8(dest, 0, sizeof(Ov96RowerAi));
    dest->unk3E0 = param_2;
    dest->unk3E5 = 4 - param_2;
    dest->unk3E4 = dest->unk3E5;
    dest->unk3E3 = 10;
    dest->unk3E2 = dest->unk3E3;
    return dest;
}

void ov96_02200E78(Ov96RowerAi *param_1, s32 param_2, Ov96Rower *param_3);

void ov96_02200E78(Ov96RowerAi *param_1, s32 param_2, Ov96Rower *param_3) {
    param_1->refs[param_2].rower = param_3;
    return;
}

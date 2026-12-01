#include "global.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "font.h"
#include "gf_gfx_planes.h"
#include "overlay_96_ov96_hud.h"

extern WindowTemplate ov96_0221C028[];
void ov96_021F4558(Ov96Hud *hud);

void ov96_021F4558(Ov96Hud *hud) {
    u32 uVar1;

    uVar1 = 0;
    do {
        AddWindow(hud->bgConfig, &hud->windows[uVar1], &ov96_0221C028[uVar1]);
        uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 5);
    BG_FillCharDataRange(hud->bgConfig, GF_BG_LYR_MAIN_CNT, 0, 1, 0);
    LoadFontPal0(GF_PAL_LOCATION_SUB_BG, GF_PAL_SLOT_15_OFFSET, hud->heapId);
}

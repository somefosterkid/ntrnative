#include "global.h"

#include "overlay_96_ov96hurdle_hud.h"
#include "overlay_96_ov96_sprite_mgr.h"

void ov96_02208864(Ov96HurdleHud *hud, s32 param_2);

void ov96_02208864(Ov96HurdleHud *hud, s32 param_2) {
    ov96_021EB564(hud->unk_17C[param_2][hud->unk_1A2], 2);
    ov96_021EB52C(hud->unk_17C[param_2][hud->unk_1A2], 1, 1);
    hud->unk_1A2 = (hud->unk_1A2 + 1) % 2;
    return;
}

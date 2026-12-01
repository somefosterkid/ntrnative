#include "global.h"

#include "overlay_96_ov96_effect_work.h"
#include "overlay_96_ov96_mon_icon_work.h"
#include "overlay_96_ov96_sprite_mgr.h"

void ov96_021FC630(Ov96EffectWork *work, Ov96SpriteMgr *mgr, u8 vram) {
    u8 i, j;
    for (i = 0; i < OV96_EFFECT_LANES; i++) {
        for (j = 0; j < OV96_EFFECT_ENTRIES; j++) {
            Ov96EffectEntry *e = &work->lanes[i].entries[j];
            e->obj = ov96_021EB3E4(mgr, vram, 1, 0x6A, 10);
            ov96_021EB52C(e->obj, 1, 0);
            ov96_021EB630(e->obj, 5);
        }
    }
}

#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_effect_work.h"
#include "overlay_96_ov96_sprite_mgr.h"

void ov96_021FC6EC(Ov96EffectWork *work, u32 lane, s32 dy) {
    VecFx32 pos;
    Ov96EffectLane *row;
    u8 i;

    if (lane >= 3U) {
        GF_AssertFail();
    }
    row = &work->lanes[lane];
    i = 0;
    do {
        Ov96EffectEntry *entry = &row->entries[i];
        if (entry->active != 0) {
            pos = *ov96_021EB594(entry->obj);
            pos.y += dy << 0xC;
            ov96_021EB588(entry->obj, &pos);
            if (ov96_021EB57C(entry->obj) == 0) {
                ov96_021FC758(entry);
            }
        }
        i += 1;
    } while ((u32)i < 5U);
}

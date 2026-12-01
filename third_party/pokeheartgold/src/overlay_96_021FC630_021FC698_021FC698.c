#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_effect_work.h"
#include "overlay_96_ov96_sprite_mgr.h"

void ov96_021FC698(Ov96EffectWork *work, u32 lane, VecFx32 *pos) {
    Ov96EffectLane *row;
    Ov96EffectEntry *entry;

    if (lane >= 3U) {
        GF_AssertFail();
    }
    row = &work->lanes[lane];
    entry = &row->entries[row->next];
    if (entry->active == 0) {
        ov96_021EB52C(entry->obj, 1, 1);
        ov96_021EB564(entry->obj, 1);
        ov96_021EB588(entry->obj, pos);
        entry->active = 1;
        row->next = (row->next + 1) % 5U;
        return;
    }
    GF_AssertFail();
}

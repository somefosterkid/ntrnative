#include "global.h"

#include "overlay_96_ov96_effect_work.h"
#include "overlay_96_ov96_sprite_mgr.h"

void ov96_021FC758(Ov96EffectEntry *entry) {
    entry->active = 0;
    ov96_021EB52C(entry->obj, 1, 0);
}

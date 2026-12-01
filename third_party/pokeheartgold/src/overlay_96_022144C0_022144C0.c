#include "global.h"

#include "overlay_96_app_02210C98.h"

struct UnkPair_ov96_022144C0;

typedef struct UnkPair_ov96_022144C0 {
    u8 *key;
    Ov96App_02210C98_Unit *entry;
} UnkPair_ov96_022144C0;

void ov96_021EABA8(void *arg0, u32 priority);

void ov96_022144C0(Ov96App_02210C98_Unit *param_1, u8 *param_2);

void ov96_022144C0(Ov96App_02210C98_Unit *param_1, u8 *param_2) {
    UnkPair_ov96_022144C0 pairs[3];
    UnkPair_ov96_022144C0 *slots[3];
    UnkPair_ov96_022144C0 *hi;
    UnkPair_ov96_022144C0 *lo;
    u8 i;

    for (i = 0; i < 3; i++) {
        pairs[i].key = param_2 + i;
        pairs[i].entry = &param_1[i];
    }

    if (*pairs[0].key >= *pairs[1].key) {
        hi = &pairs[0];
        lo = &pairs[1];
    } else {
        hi = &pairs[1];
        lo = &pairs[0];
    }

    if (*hi->key >= *pairs[2].key) {
        if (*lo->key >= *pairs[2].key) {
            slots[0] = hi;
            slots[1] = lo;
            slots[2] = &pairs[2];
        } else {
            slots[0] = hi;
            slots[1] = &pairs[2];
            slots[2] = lo;
        }
    } else {
        slots[0] = &pairs[2];
        slots[1] = hi;
        slots[2] = lo;
    }

    for (i = 0; i < 3; i++) {
        ov96_021EABA8(slots[i]->entry->unk_0, i + 8);
    }
}

#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"

#include "error_handling.h"


void ov96_021F3298(void *arg0, s32 arg1);

void ov96_021F3298(void *arg0, s32 arg1) {
    Ov96ArenaItemSlots *slots = arg0;
    s32 i;

    for (i = 0; i < 8; i++) {
        Ov96ArenaItemSlot *slot = &slots->slot[i];

        if (arg1 == slot->kind) {
            slot->kind = 0xF;
            slot->spawn = NULL;
            slot->used = 0;
            ov96_021EB52C(slot->obj, 0, 0);
        }
    }
}

s32 ov96_021F32C4(u32 arg0);

s32 ov96_021F32C4(u32 arg0) {
    s32 v0;

    v0 = 0;
    switch (arg0) {
    case 1:
        v0 = 1;
        break;
    case 2:
        v0 = 2;
        break;
    case 3:
        v0 = 3;
        break;
    case 5:
        v0 = 4;
        break;
    default:
        GF_AssertFail();
        break;
    }
    return v0;
}

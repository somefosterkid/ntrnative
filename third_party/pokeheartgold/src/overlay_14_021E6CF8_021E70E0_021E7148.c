#include "global.h"
#include "overlay_14_move_owner.h"
#include "overlay_14_box_funcs.h"

s32 ov14_021F3190(void *, u32, s32);

void ov14_021E7148(UnkStruct_ov14_boxapp *arg0, MoveSet *arg1) {
    u8 sp0[5];
    u32 i;
    MoveEntry *e;

    e = arg1->e;
    for (i = 0; i < 7; i++) {
        if (e[i].active != 0) {
            sp0[i] = arg0->sys->unk_4094[e[i].idx];
        }
    }
    e = arg1->e;
    for (i = 0; i < 7; i++) {
        if (e[i].active != 0) {
            if (!(0x80 & e[i].arg)) {
                arg0->sys->unk_4094[e[i].arg] = sp0[i];
                ov14_021F3190(arg0->sys, e[i].arg, 1);
            } else {
                if ((u32)e[i].idx >= 0x1E) {
                    arg0->sys->unk_4094[0x23] = sp0[i];
                }
                ov14_021F3190(arg0->sys, e[i].idx, 1);
            }
        }
    }
}

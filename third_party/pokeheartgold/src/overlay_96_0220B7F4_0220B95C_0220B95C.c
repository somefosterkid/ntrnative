#include "global.h"

#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

s32 ov96_0220C578(void *, s32);

void ov96_0220B95C(UnkStruct_ov96_0220B9A8 *arg0);

void ov96_0220B95C(UnkStruct_ov96_0220B9A8 *arg0) {
    arg0->phase++;
    if (arg0->phase >= 0xA) {
        ov96_0220C578(arg0, 0);
    }
}

#include "global.h"

#include "overlay_96_ov96rival.h"

void ov96_0220CD84(Ov96Rival *arg0, s32 arg1);

void ov96_0220CD84(Ov96Rival *arg0, s32 arg1) {
    s32 v;
    if (arg1 != 1) {
        if (arg1 == 2) {
            arg0->unk_18_0 = 0;
        }
    } else {
        v = arg0->key - 10;
        if (v > 100) {
            v = 100;
        } else if (v < 0) {
            v = 0;
        }
        arg0->key = v;
        arg0->idx++;
        if (arg0->idx >= 3) {
            arg0->idx = 0;
        }
    }
    arg0->mode = arg1;
    arg0->cnt = 0;
}

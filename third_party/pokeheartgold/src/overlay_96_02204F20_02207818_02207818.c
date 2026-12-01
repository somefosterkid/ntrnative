#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96hurdle_work.h"

void ov96_02207800(Ov96HurdleRing *);

void ov96_02207818(Ov96HurdleRing *work);

void ov96_02207818(Ov96HurdleRing *work) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (work->slots[i].unk_0 == 0) {
            work->slots[i].value = work->cur;
            work->slots[i].pt.x = work->points[work->cur].x;
            work->slots[i].pt.y = work->points[work->cur].y;
            ov96_02207800(work);
            work->slots[i].unk_0 = 1;
            return;
        }
    }
    GF_AssertFail();
}

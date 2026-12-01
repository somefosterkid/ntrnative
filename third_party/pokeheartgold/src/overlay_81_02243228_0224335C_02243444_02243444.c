#include "global.h"

#include "overlay_81.h"

s32 ov81_0224141C(void *, s32);

s32 ov81_022416CC(void *, s32);

void ov81_02243444(void *arg0, s32 arg1) {
    if (arg1 >= 6) {
        ov81_0224141C(arg0, arg1);
        return;
    }
    ov81_022416CC(arg0, arg1);
}

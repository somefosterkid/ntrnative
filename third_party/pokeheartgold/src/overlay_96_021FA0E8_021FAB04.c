#include "global.h"

s32 ov96_021FAB04(s32 arg0, s16 *arg1);

s32 ov96_021FAB04(s32 arg0, s16 *arg1) {
    s32 v0;
    s32 v1;

    v1 = 0;
    v0 = arg1[1] + arg1[3];
    if ((arg0 >= v0) && ((s32)(arg0 - 0x18) < v0)) {
        v1 = 1;
    }
    return v1;
}

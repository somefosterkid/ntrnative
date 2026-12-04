#include "global.h"

#include "unk_02031B0C.h"

s32 sub_02031CA0(SaveApricornBox *arg0);

s32 sub_02031CA0(SaveApricornBox *arg0) {
    u32 v0;

    if (sub_02031C08(arg0) == 0) {
        return 0;
    }
    v0 = arg0->mixProgress;
    if (v0 < 0x32U) {
        return 1;
    }
    if (v0 < 0x50U) {
        return 2;
    }
    return 3;
}

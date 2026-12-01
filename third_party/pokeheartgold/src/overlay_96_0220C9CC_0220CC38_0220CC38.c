#include "global.h"

#include "overlay_96_ov96rival.h"

#include "error_handling.h"
#include "math_util.h"

extern u32 ov96_0221CE14[];

extern s32 ov96_0221CE24[];

extern u32 ov96_0221CE34[];

extern s32 ov96_0221CE48[];

s32 ov96_0220CC38(Ov96Rival *arg0);

s32 ov96_0220CC38(Ov96Rival *arg0) {
    s32 i;
    s32 sum;
    u8 roll;
    sum = 0;
    roll = (u8)(MTRandom() % 100U);
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    for (i = 0; i < 5; i++) {
        if (arg0->statBits[arg0->idx].cur >= ov96_0221CE34[i]) {
            sum += ov96_0221CE48[i];
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (arg0->key >= ov96_0221CE14[i]) {
            sum += ov96_0221CE24[i];
            break;
        }
    }
    if (roll < sum) {
        return 1;
    }
    return 0;
}

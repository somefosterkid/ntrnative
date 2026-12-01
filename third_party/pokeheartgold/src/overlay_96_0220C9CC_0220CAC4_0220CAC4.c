#include "global.h"

#include "math_util.h"
#include "pokeathlon/pokeathlon.h"
#include "overlay_96_ov96rival.h"

s32 ov96_0220CCBC(Ov96Rival *);

s32 ov96_0220CD00(Ov96Rival *);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021E8228(PokeathlonCourseData *, u32, u32, s32, s32);
#else
void ov96_021E8228(PokeathlonCourseData *, u8, u8, s32, s32);
#endif

s32 ov96_0220CC38(Ov96Rival *, u32);

s32 ov96_0220CD84(Ov96Rival *, s32);

s32 ov96_0220CE04(Ov96Rival *, s32);

s32 ov96_0220D0F8(Ov96Rival *);

s32 ov96_0220CAC4(Ov96Rival *arg0);

s32 ov96_0220CAC4(Ov96Rival *arg0) {
    s32 var_r4;

    var_r4 = 0;
    arg0->cnt++;
    if (arg0->cnt >= arg0->lim) {
        if (ov96_0220CD00(arg0) != 0) {
            ov96_0220D0F8(arg0);
            ov96_021E8228(arg0->course, arg0->bhi, arg0->idx, 7, 1);
            ov96_0220CD84(arg0, 1);
        } else {
            if (ov96_0220CCBC(arg0) != 0) {
                var_r4 += 2;
            }
            if (arg0->flag != 0) {
                if (arg0->n >= 2 && ov96_0220CC38(arg0, arg0->flag) != 0) {
                    ov96_0220CE04(arg0, 2 & var_r4);
                }
            } else {
                ov96_0220CE04(arg0, 2 & var_r4);
            }
        }
        arg0->cnt = 0;
        arg0->lim = MTRandom() % 3 + 4;
    }
    if (arg0->flag != 0) {
        arg0->n++;
        if (arg0->n >= 10) {
            arg0->n = 0;
            arg0->flag = 0;
        }
    }
    return var_r4;
}

s32 ov96_0220CBC0(Ov96Rival *arg0);

s32 ov96_0220CBC0(Ov96Rival *arg0) {
    arg0->cnt++;
    if (arg0->cnt >= 0x1A) {
        ov96_0220CD84(arg0, 0);
    }
    return 0;
}

s32 ov96_0220CBEC(Ov96Rival *arg0);

s32 ov96_0220CBEC(Ov96Rival *arg0) {
    arg0->cnt++;
    if (arg0->cnt >= 0x2A) {
        ov96_0220CD84(arg0, 0);
    }
    return 0;
}

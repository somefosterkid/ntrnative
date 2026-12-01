#include "global.h"

void ov96_021F6524(s32 (*arg0)[0x80], s32 arg1, u8 arg2, u8 arg3);

void ov96_021F6424(s32 (*arg0)[0x80]);

void ov96_021F64A0(s32 (*arg0)[0x80], s32 arg1, s32 *arg2);

void ov96_021F6424(s32 (*arg0)[0x80]) {
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 (*v7)[0x80];

    v7 = arg0;
    ov96_021F6524(arg0, 0, 0, 1);
    ov96_021F6524(v7, 1, 1, 2);
    ov96_021F6524(v7, 2, 2, 0);
    v6 = 0;
    do {
        v1 = v7[1][v6];
        v7[0][v6] = v1;
        v0 = v7[2][v6];
        if (v1 > v0) {
            v7[0][v6] = v0;
        }
        v2 = v7[3][v6];
        if (v7[0][v6] > v2) {
            v7[0][v6] = v2;
        }
        v3 = v7[4][v6];
        if (v7[0][v6] > v3) {
            v7[0][v6] = v3;
        }
        v4 = v7[5][v6];
        if (v7[0][v6] > v4) {
            v7[0][v6] = v4;
        }
        v5 = v7[6][v6];
        if (v7[0][v6] > v5) {
            v7[0][v6] = v5;
        }
        v6 += 1;
    } while (v6 < 0x80);
}

void ov96_021F64A0(s32 (*arg0)[0x80], s32 arg1, s32 *arg2) {
    s32 *v7;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v8;
    s32 (*v6)[0x80];

    v6 = arg0;
    v7 = arg2;
    v8 = 0;
    do {
        *v7 = 0;
        if (1 & arg1) {
            v0 = v6[1][v8];
            if ((s32)*v7 > v0) {
                *v7 = v0;
            }
            v1 = v6[4][v8];
            if ((s32)*v7 > v1) {
                *v7 = v1;
            }
        }
        if (2 & arg1) {
            v2 = v6[2][v8];
            if ((s32)*v7 > v2) {
                *v7 = v2;
            }
            v3 = v6[5][v8];
            if ((s32)*v7 > v3) {
                *v7 = v3;
            }
        }
        if (arg1 & 4) {
            v4 = v6[3][v8];
            if ((s32)*v7 > v4) {
                *v7 = v4;
            }
            v5 = v6[6][v8];
            if ((s32)*v7 > v5) {
                *v7 = v5;
            }
        }
        v7 += 1;
        v8 += 1;
    } while (v8 < 0x80);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
// Fills row 4 + arg1 with a linear interpolation between the entries of rows arg2 + 1 / arg3 + 1 picked by
// the smaller / larger of the two row-7 entries.
void ov96_021F6524(s32 (*arg0)[0x80], s32 arg1, u8 arg2, u8 arg3) {
    s32 *lo;
    s32 *hi;
    u8 *loIdx;
    u8 *hiIdx;
    s32 loVal;
    s32 hiVal;
    s32 n;
    s32 i;

    if (arg0[7][arg2] > arg0[7][arg3]) {
        lo = &arg0[7][arg3];
        hi = &arg0[7][arg2];
        loIdx = &arg3;
        hiIdx = &arg2;
    } else {
        lo = &arg0[7][arg2];
        hi = &arg0[7][arg3];
        loIdx = &arg2;
        hiIdx = &arg3;
    }
    for (i = 0; i < 0x80; i++) {
        arg0[4 + arg1][i] = 0;
    }
    loVal = arg0[*loIdx + 1][*lo];
    hiVal = arg0[*hiIdx + 1][*hi];
    n = *hi - *lo;
    for (i = 0; i < n - 1; i++) {
        arg0[4 + arg1][*lo + i + 1] = loVal + (i + 1) * (hiVal - loVal) / n;
    }
}
#endif

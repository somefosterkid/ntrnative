#include "global.h"

#include "math_util.h"

#include "overlay_96_rd_runner.h"

u32 ov96_02215E68(struct PokeathlonCourseData *, s32);

static s32 ov96_0221A3AC(Ov96RdRunner *arg0);

static s32 ov96_0221A3AC(Ov96RdRunner *arg0) {
    s32 v2;
    u32 v0;
    u32 v1;

    v1 = MTRandom() % 100U;
    v2 = 0;
    v0 = ov96_02215E68(arg0->data, (u8)arg0->idx);
    if (v0 < 0xAU) {
        v2 = 0x64;
    } else if (v0 < 0x14U) {
        v2 = 0x46;
    } else if (v0 < 0x1EU) {
        v2 = 0x32;
    } else if (v0 < 0x28U) {
        v2 = 0x1E;
    } else if (v0 < 0x32U) {
        v2 = 0xA;
    }
    if ((s32)v1 < v2) {
        return 1;
    }
    return 0;
}

s32 ov96_02215DBC(struct PokeathlonCourseData *, s32);

void *ov96_02215DD4(struct PokeathlonCourseData *, s32);

s32 ov96_02215E94(struct PokeathlonCourseData *, s32);

s32 ov96_02215EB0(struct PokeathlonCourseData *, s32);

s32 ov96_02215ECC(struct PokeathlonCourseData *, s32);

s32 ov96_02215F80(struct PokeathlonCourseData *, s32, s32 *);

void ov96_0221A08C(Ov96RdRunner *);

void ov96_0221A314(Ov96RdRunner *);

void ov96_0221A400(Ov96RdRunner *arg0);

void ov96_0221A400(Ov96RdRunner *arg0) {
    s32 v0;
    s32 v6;
    s8 v3;
    void *v1;
    void *v2;

    if (ov96_02215E94(arg0->data, (u8)arg0->idx) != 0) {
        return;
    }
    if ((arg0->unk8_5 != 0) && (arg0->unk8_4 == 0)) {
        ov96_02215DBC(arg0->data, (u8)arg0->idx);
        if ((ov96_02215DBC(arg0->data, arg0->target) == 3) || (ov96_02215E94(arg0->data, arg0->target) != 0) || (ov96_02215EB0(arg0->data, (u8)arg0->idx) != 0)) {
            v1 = ov96_02215DD4(arg0->data, (u8)arg0->idx);
            *(s16 *)(&v0) = (s16)((s32) * (s32 *)v1 >> 0xC);
            *(s16 *)((u8 *)(&v0) + 2) = (s16)((s32) * (s32 *)((u8 *)v1 + 4) >> 0xC);
            ov96_02215F80(arg0->data, (u8)arg0->idx, &v0);
            arg0->unk8_5 = 0;
        } else {
            v2 = ov96_02215DD4(arg0->data, arg0->target);
            *(s16 *)(&v0) = (s16)((s32) * (s32 *)v2 >> 0xC);
            *(s16 *)((u8 *)(&v0) + 2) = (s16)((s32) * (s32 *)((u8 *)v2 + 4) >> 0xC);
            ov96_02215F80(arg0->data, (u8)arg0->idx, &v0);
        }
    }
    if (arg0->unk8_4 != 0) {
        if (ov96_02215ECC(arg0->data, (u8)arg0->idx) != 0) {
            v6 = ov96_02215DBC(arg0->data, (u8)arg0->idx);
            ov96_0221A314(arg0);
            if (v6 == 3) {
                arg0->unk8_4 = 0;
            }
        }
    } else {
        arg0->state = (s8)(arg0->state - 1);
        v3 = arg0->state;
        if ((s32)v3 <= 0) {
            if ((s32)v3 < 0) {
                arg0->state = 0;
            }
            arg0->unk6 = (s8)(arg0->unk6 - 1);
            if ((s32)arg0->unk6 <= 0) {
                arg0->unk6 = 3;
                if (ov96_02215ECC(arg0->data, (u8)arg0->idx) != 0) {
                    ov96_0221A08C(arg0);
                    arg0->unk5 = (s8)(arg0->unk5 - 1);
                    if ((s32)arg0->unk5 <= 0) {
                        if (ov96_0221A3AC(arg0) != 0) {
                            arg0->unk8_4 = 1;
                        }
                        arg0->unk5 = 0;
                    }
                }
            }
        }
    }
}

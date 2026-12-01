#include "global.h"

#include "error_handling.h"
#include "fx_util.h"
#include "overlay_96_ov96_02203468work.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_ov96_pic_panel.h"
#include "pokeathlon/pokeathlon.h"
#include "unk_02005D10.h"

// Asm-only on the DS (asm/overlay_96_02201EF0_022021D4_02202958.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
struct Ov96SpriteSetElem;

void ov96_02202958(PokeathlonCourseData *course);
void ov96_021E6454(PokeathlonCourseData *course, s32 arg1);
void ov96_021EAC5C(struct Ov96SpriteSetElem *elem, u32 animId);
int ov96_021EAD78(struct Ov96SpriteSetElem *elem);
void ov96_022038A0(Ov96_02203468Work *work, u16 arg1);
void ov96_02203970(Ov96_02203468Work *work, s16 arg1);
void ov96_02203BD0(Ov96PicPanel *panel, s32 arg1);
void ov96_02203CA4(Ov96PicPanel *panel, u32 index, s32 anim);
int ov96_02203CC4(Ov96PicPanel *panel, u32 index);
void ov96_02203CD4(Ov96PicPanel *panel);
void ov96_02204134(f32 x, f32 y, s32 *outX, s32 *outY);
extern VecFx32 ov96_0221C7C4;
extern VecFx32 ov96_0221C98C[];

// Tally u16s[4 + slot] (12 slots, 3 per course): bits 0..5 x, 6..11 y, 12 flag, 13 touched, 14..15 state.
// u16s[course]: bits 0..9 value, bits 10..15 per-slot levels (2 bits each). u32s[8]: bits 25..31 count,
// bits 2*slot..+1 per-slot state.

// Rotates the cell (x, y) of the field around its centre by 90 degrees * (4 - course).
static void ov96_02202958_RotateCell(u8 rot, s32 *x, s32 *y) {
    MtxFx43 mtx;
    VecFx32 in;
    VecFx32 out;

    in.x = *x << 12;
    in.z = *y << 12;
    in.y = 0;
    in.x -= 0x21000;
    in.z -= 0x21000;
    MTX_RotY43_(&mtx, FX_SinIdx(rot << 14), FX_CosIdx(rot << 14));
    MTX_MultVec43(&in, &mtx, &out);
    out.x += 0x21000;
    out.z += 0x21000;
    *x = out.x / 0x1000;
    *y = out.z / 0x1000;
}

void ov96_02202958(PokeathlonCourseData *course) {
    Ov96_02203468Work *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    u8 *dataArea = PokeathlonCourse_GetDataCopyArea(course);
    PokeathlonTally *tally = ov96_021E8A20(dataArea + 0xF0);
    u32 courseIdx = ov96_021E5F24(course) & 0xFF;
    u8 count = tally->u32s[8] >> 0x19 & 0x7F;
    u8 rot;
    u32 first;
    s32 i;
    s32 j;
    s32 slot;
    s32 start;
    u8 flag;
    u8 state;
    u8 kind;
    u16 bits;

    if (count == 0) {
        first = 0;
    } else {
        first = (count - 1) & 0xFF;
    }
    ov96_022038A0(work, first);
    ov96_02203BD0(work->unk_5E0, tally->u16s[courseIdx] & 0x3FF);
    rot = 4 - courseIdx;
    for (i = 0; i < 12; i++) {
        bits = tally->u16s[4 + i];
        if ((u8)((bits >> 13) & 1) != 0 && courseIdx == i / 3) {
            VecFx32 pos;
            s32 cx;
            s32 cy;
            s32 px;
            s32 py;

            j = i % 3;
            ov96_021EB52C(work->unk_64[j], 1, 1);
            ov96_021EB564(work->unk_64[j], 6);
            cy = ((bits >> 6) & 0x3F) + 1;
            cx = (bits & 0x3F) + 1;
            if (courseIdx != 0) {
                ov96_02202958_RotateCell(rot, &cx, &cy);
            }
            ov96_02204134((f32)cx, (f32)cy, &px, &py);
            pos.x = px << 12;
            pos.y = py << 12;
            pos.z = 0;
            pos.y = ((py - 8) - py / 20) << 12;
            ov96_021EB588(work->unk_64[j], &pos);
            PlaySE(0x88F);
        }
    }
    slot = courseIdx * 3;
    for (j = 0; j < 3; j++, slot++) {
        Ov96_02203468Work_Item *item;

        slot &= 0xFF;
        item = &work->items[slot];
        bits = tally->u16s[4 + slot];
        kind = (bits >> 14) & 3;
        if (kind == 1) {
            ov96_021EB52C(item->unk_0, 1, 1);
            ov96_02203BC0(work->unk_5E0, j & 0xFF, 0);
        } else if (kind == 2) {
            ov96_021EB52C(item->unk_0, 1, 0);
            ov96_02203BC0(work->unk_5E0, j & 0xFF, 1);
        } else {
            ov96_021EB52C(item->unk_0, 1, 0);
            ov96_02203BC0(work->unk_5E0, j & 0xFF, 0);
        }
        flag = (bits >> 12) & 1;
        state = (tally->u32s[8] >> (slot * 2)) & 3;
        if (kind == 1) {
            ov96_02203CA4(work->unk_5E0, j & 0xFF, 10);
            item->unk_1C = 10;
            if (IsSEPlaying(0x890) == 0) {
                PlaySE(0x890);
            }
            if (flag) {
                PlaySE(0x8B0);
            }
        } else if (flag) {
            ov96_02203CA4(work->unk_5E0, j & 0xFF, 7);
            item->unk_1C = 7;
            PlaySE(0x8B0);
            ov96_02203CD4(work->unk_5E0);
        } else if (state == 1 && item->unk_1E == 0) {
            if (kind == 1) {
                GF_AssertFail();
            }
            ov96_02203CA4(work->unk_5E0, j & 0xFF, 4);
            item->unk_1C = 4;
            item->unk_1E = 1;
            if (work->unk_5EF[j] == 0) {
                PlaySE(0x8AC);
            }
        } else {
            BOOL done = FALSE;

            if (item->unk_1C == 10) {
                done = TRUE;
            } else if (ov96_02203CC4(work->unk_5E0, j & 0xFF) == 0) {
                done = TRUE;
            }
            if (done) {
                ov96_02203CA4(work->unk_5E0, j & 0xFF, 1);
                item->unk_1C = 1;
            }
        }
        if (state != 1) {
            item->unk_1E = 0;
        }
    }
    start = ((courseIdx + 1) * 3) % 12;
    slot = start & 0xFF;
    for (i = 0; i < 9; i++, slot++) {
        Ov96_02203468Work_Item *item;
        s32 lo;
        s32 hi;

        slot = (slot % 12) & 0xFF;
        item = &work->items[slot];
        kind = (tally->u16s[4 + slot] >> 14) & 3;
        if (kind == 1) {
            ov96_021EB52C(item->unk_0, 1, 1);
            ov96_021EB52C(work->unk_70[i], 1, 0);
        } else if (kind == 2) {
            ov96_021EB52C(item->unk_0, 1, 0);
            ov96_021EB52C(work->unk_70[i], 1, 1);
        } else {
            ov96_021EB52C(item->unk_0, 1, 0);
            ov96_021EB52C(work->unk_70[i], 1, 0);
        }
        bits = tally->u16s[4 + slot];
        flag = (bits >> 12) & 1;
        state = (tally->u32s[8] >> (slot * 2)) & 3;
        lo = bits & 0x3F;
        hi = (bits >> 6) & 0x3F;
        if (kind == 1) {
            ov96_021EAC5C(work->unk_94[i], 0x14);
            item->unk_1C = 0x14;
            if (IsSEPlaying(0x890) == 0) {
                PlaySE(0x890);
            }
        } else if (flag) {
            ov96_021EAC5C(work->unk_94[i], 0x16);
            item->unk_1C = 0x16;
        } else if (state == 1 && lo + 1 == ov96_0221C98C[slot].x / 0x1000 && hi + 1 == ov96_0221C98C[slot].z / 0x1000) {
            if (kind == 1) {
                GF_AssertFail();
            }
            ov96_021EAC5C(work->unk_94[i], 0x10);
            item->unk_1C = 0x10;
        } else {
            BOOL done = FALSE;

            if (item->unk_1C == 0x14) {
                done = TRUE;
            } else if (ov96_021EAD78(work->unk_94[i]) == 0) {
                done = TRUE;
            }
            if (done) {
                ov96_021EAC5C(work->unk_94[i], 0);
                item->unk_1C = 0;
            }
        }
    }
    for (i = 0; i < 12; i++) {
        Ov96_02203468Work_Ball *ball = &work->balls[i];

        state = (tally->u32s[8] >> (i * 2)) & 3;
        if ((u8)(state - 1) <= 1) {
            VecFx32 pos2;
            VecFx32 scl;
            s32 cx;
            s32 cy;
            s32 px;
            s32 py;
            u32 level;
            u32 grp;
            u32 rem;
            f32 fA;

            ball->unk_42 = 0;
            if (state != 2) {
                ov96_021EB52C(ball->unk_4, 1, 1);
            } else {
                ov96_021EB52C(ball->unk_4, 1, 0);
            }
            ov96_021EB52C(ball->unk_0, 1, 1);
            grp = i / 3;
            rem = i % 3;
            level = (u8)(((u8)((tally->u16s[grp] >> 10) & 0x3F) >> (rem * 2)) & 3);
            cx = (tally->u16s[4 + i] & 0x3F) + 1;
            cy = (tally->u16s[4 + i] >> 6 & 0x3F) + 1;
            if (courseIdx != 0) {
                ov96_02202958_RotateCell(rot, &cx, &cy);
            }
            ov96_02204134((f32)cx, (f32)cy, &px, &py);
            pos2.x = px << 12;
            pos2.y = py << 12;
            pos2.z = 0;
            ov96_021EB588(ball->unk_4, &pos2);
            pos2.y = ((py - 8) - py / 20) << 12;
            ov96_021EB588(ball->unk_0, &pos2);
            scl = ov96_0221C7C4;
            fA = (((f32)py + 312.0) / 752.0) * (1.0 + (f32)level / 3.0);
            scl.x = fA * 4096.0f;
            scl.y = fA * 4096.0f;
            ov96_021EB5A0(ball->unk_4, &scl, 2);
            ov96_021EB5A0(ball->unk_0, &scl, 2);
            ov96_021EB5A0(ball->unk_8, &scl, 2);
            if (grp == courseIdx && level != work->unk_5EC[rem]) {
                PlaySE(0x8B1);
                work->unk_5EC[rem] = level;
            }
        } else {
            ov96_021EB52C(ball->unk_4, 1, 0);
            ov96_021EB52C(ball->unk_0, 1, 0);
            if (state == 3 && ball->unk_42 == 0) {
                ball->unk_42 = 1;
                ov96_021EB588(ball->unk_8, ov96_021EB594(ball->unk_0));
                ov96_021EB564(ball->unk_8, 3);
                ov96_021EB52C(ball->unk_8, 1, 1);
                if (i / 3 == courseIdx) {
                    PlaySE(0x8B3);
                    work->unk_5EF[i % 3] = 0;
                    work->unk_5EC[i % 3] = 0;
                }
            }
        }
    }
    ov96_02203970(work, courseIdx);
    ov96_021E6454(course, count * 0x1E);
}
#endif

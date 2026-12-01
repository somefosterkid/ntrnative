#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_hurdle_cpu.h"
#include "overlay_96_ov96hurdle_work.h"

// Asm-only on the DS (asm/overlay_96_02204F20_02205520.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
#include <string.h>

void ov96_022055AC(PokeathlonCourseData *course);
void ov96_02205AFC(Ov96HurdleWork *work, Ov96HurdleRace *pkt);
s32 ov96_02205DD4(Ov96HurdleWork *work, s32 idx, s32 x, s32 y);
void ov96_02205E30(PokeathlonCourseData *course);
f32 ov96_022073F0(Ov96HurdleRunner *runner, s32 idx);
void ov96_02207400(VecFx32 *a, VecFx32 *b, VecFx32 *out);
void ov96_02207870(Ov96HurdleWork *work);
u32 ov96_022079B8(VecFx32 *vel);

static void ov96_022055AC_ClearTarget(Ov96HurdleWork *work, Ov96HurdleRunner *r, s32 i) {
    work->unk_334[i] = 0;
    r->holdFrames = 0;
    r->tgtA.x = 0;
    r->tgtA.y = 0;
    r->tgtA.z = 0;
    r->tgtB = r->tgtA;
}

void ov96_022055AC(PokeathlonCourseData *course) {
    u8 *area = PokeathlonCourse_GetDataCopyArea(course);
    Ov96HurdleWork *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    s32 i;

    if (ov96_021E5F24(course) != 0) {
        return;
    }
    if (work->unk_50E != 0) {
        ov96_02205AFC(work, ov96_021E8A20(area + 0x28));
        return;
    }
    memcpy(ov96_021E8A20(area + 0x50), ov96_021E8A20(area), OV96_HURDLE_INPUT_COPY_SIZE);
    if (work->unk_50C != 0) {
        work->unk_50C--;
    }
    ov96_02208B34(work->cpu);
    work->unk_51B = 0;
    for (i = 0; i < 4; i++) {
        Ov96HurdleRunner *r = &work->runners[i];
        Ov96HurdleTouch *touch = &work->touch[i];
        Ov96HurdleInput *in = ov96_021E8A20(area + 0x50 + i * sizeof(Ov96HurdleInput));

        if (in->active != 0) {
            if (touch->down != 0 && touch->held != 0) {
                touch->down = 0;
            } else if (touch->down == 0 && touch->held == 0) {
                touch->down = 1;
                touch->held = 1;
            }
        } else {
            touch->down = 0;
            touch->held = 0;
        }
        if (r->unk_9C != 0) {
            if (r->unk_9D == 1 && in->phase == 1) {
                r->unk_B1 = (r->unk_B1 + 1) % 3;
                r->unk_9D = 2;
                r->unk_B0 = 1;
            } else if (r->unk_9D == 2 && in->phase == 2) {
                r->unk_9D = 0;
                r->unk_9C = 0;
                r->unk_AB = 0;
                r->unk_B0 = 1;
            }
            ov96_022055AC_ClearTarget(work, r, i);
        } else if (r->unk_A6 == 1 || r->active != 0 || r->unk_AB != 0) {
            ov96_022055AC_ClearTarget(work, r, i);
        } else {
            BOOL move = FALSE;
            BOOL clear = FALSE;

            if (touch->down != 0) {
                if (ov96_02205DD4(work, i, in->x, in->y) != 0) {
                    work->unk_334[i] = 1;
                    r->tgtA.x = in->x << 12;
                    r->tgtA.y = in->y << 12;
                    r->tgtA.z = 0;
                    r->tgtB = r->tgtA;
                }
                move = TRUE;
            } else if (touch->held != 0) {
                if (r->holdFrames < 0xFF) {
                    r->holdFrames++;
                } else {
                    work->unk_510 = 1;
                }
                if (work->unk_334[i] != 0) {
                    r->tgtB.x = in->x << 12;
                    r->tgtB.y = in->y << 12;
                    move = TRUE;
                }
            } else {
                if (work->unk_334[i] != 0) {
                    if (r->holdFrames <= 0x1E) {
                        r->unk_A5 = 1;
                    }
                    work->unk_334[i] = 0;
                    work->unk_510 = 0;
                }
                clear = TRUE;
                move = TRUE;
            }
            if (move) {
                if (r->unk_A5 != 0) {
                    VecFx32 zero = { 0, 0, 0 };
                    VecFx32 delta;
                    VecFx32 cur;
                    f32 limit = ov96_022073F0(r, r->unk_B1);
                    f32 mag;
                    s32 step = (s32)(4096.0 * (((double)(r->mons[r->unk_B1].speed * r->mons[r->unk_B1].power)) / 8.0));

                    VEC_Subtract(&r->tgtB, &r->tgtA, &delta);
                    VEC_MultAdd(step, &delta, &zero, &delta);
                    cur = r->vel;
                    ov96_02207400(&cur, &delta, &cur);
                    mag = (f32)VEC_Mag(&cur);
                    if (mag > 4096.0f * limit) {
                        VecFx32 zero2 = { 0, 0, 0 };

                        VEC_Normalize(&cur, &cur);
                        VEC_MultAdd((s32)(4096.0f * limit), &cur, &zero2, &r->vel);
                    } else {
                        ov96_02207400(&r->vel, &delta, &r->vel);
                    }
                    r->unk_B0 = ov96_022079B8(&r->vel);
                    work->unk_51B = 1;
                    work->unk_522 = r->pos.x / FX32_ONE;
                    work->unk_520 = r->pos.y / FX32_ONE;
                    r->unk_A5 = 0;
                }
                if (clear) {
                    ov96_022055AC_ClearTarget(work, r, i);
                }
            }
        }
    }
    ov96_02205E30(course);
    ov96_02207870(work);
    work->unk_50E = (work->unk_50C == 0);
    ov96_02205AFC(work, ov96_021E8A20(area + 0x28));
}
#endif

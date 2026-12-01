#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_rower_ai.h"
#include "overlay_96_ov96_rower_work.h"
#include "overlay_96_ov96hurdle_work.h"

// Asm-only on the DS (asm/overlay_96_021FD128_021FD46C.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
struct Ov96RowerPacket;

void ov96_021E8228(PokeathlonCourseData *, u32, u32, s32, s32);
void ov96_021FDA30(Ov96RowerWork *work, struct Ov96RowerPacket *pkt);
u32 ov96_021FDE08(Ov96RowerWork *work, s32 param_2, s32 param_3, s32 param_4);
u32 ov96_021FDE6C(void *param_1, u32 param_2, u32 param_3);
void ov96_021FDE7C(PokeathlonCourseData *course);
f32 ov96_021FF6DC(Ov96Rower *arg0, s32 arg1);
void ov96_021FF72C(VecFx32 *arg0, VecFx32 *arg1, VecFx32 *arg2);
void ov96_021FFE5C(Ov96RowerWork *work, s32 idx, s32 param_3);
u8 ov96_02200EF4(PokeathlonCourseData *course, Ov96RowerAi *ai, s32 arg2);

void ov96_021FD4D0(PokeathlonCourseData *data);

static void Ov96Rower_ClearPress(Ov96RowerWork *work, Ov96Rower *rower, s32 i) {
    work->unk3B0[i] = 0;
    rower->unkAC = 0;
    rower->unkB0.x = 0;
    rower->unkB0.y = 0;
    rower->unkB0.z = 0;
    rower->unkBC = rower->unkB0;
}

void ov96_021FD4D0(PokeathlonCourseData *data) {
    s32 i;
    Ov96RowerWork *work;
    Ov96HurdleInput *in;
    u8 *copy;
    BOOL reset;
    Ov96Rower *rower;
    f32 a;
    f32 b;
    f32 limit;
    f32 len;
    fx32 scale;
    fx32 mag;
    VecFx32 tmp;
    VecFx32 diff;

    copy = PokeathlonCourse_GetDataCopyArea(data);
    work = PokeathlonCourse_GetHeapAllocPtr4(data);
    if (ov96_021E5F24(data)) {
        return;
    }
    if (work->unk3C0) {
        ov96_021FDA30(work, ov96_021E8A20(copy + 0x28));
        return;
    }
    MI_CpuCopy8(ov96_021E8A20(copy), ov96_021E8A20(copy + 0x50), OV96_HURDLE_INPUT_COPY_SIZE);
    if (work->unk640 != 0) {
        work->unk640--;
    }
    ov96_021E8A20(copy + 0x28);
    for (i = 0; i < 4; i++) {
        in = (Ov96HurdleInput *)ov96_021E8A20(copy + 0x50 + i * 0x28);
        rower = &work->rowers[i];
        if (in->active != 0) {
            if (work->counts[i].unk0 != 0 && work->counts[i].unk4 != 0) {
                work->counts[i].unk0 = 0;
            } else if (work->counts[i].unk0 == 0 && work->counts[i].unk4 == 0) {
                work->counts[i].unk0 = 1;
                work->counts[i].unk4 = 1;
            }
        } else {
            work->counts[i].unk0 = 0;
            work->counts[i].unk4 = 0;
        }
        ov96_021FFE5C(work, i, ov96_021FDE6C(work, in->x, in->y));
        if (rower->unk9D) {
            if (rower->unk9E == 1 && in->phase == 1) {
                rower->subIdx = (rower->subIdx + 1) % 3;
                rower->unk9E = 2;
            } else if (rower->unk9E == 2 && in->phase == 2) {
                rower->unk9E = 0;
                rower->unk9D = 0;
                rower->unkA3 = 0;
            }
            Ov96Rower_ClearPress(work, rower, i);
        } else if (rower->subs[rower->subIdx].unk18 == 2) {
            Ov96Rower_ClearPress(work, rower, i);
        } else if (rower->unkA9) {
            Ov96Rower_ClearPress(work, rower, i);
        } else {
            reset = FALSE;
            if (work->counts[i].unk0 != 0) {
                if (ov96_021FDE6C(work, in->x, in->y)) {
                    rower->unk9D = 1;
                    rower->unk9E = 1;
                    ov96_021E8228(data, rower->unkD0, rower->subIdx, 7, 1);
                } else if (ov96_021FDE08(work, i, in->x, in->y)) {
                    work->unk3B0[i] = 1;
                    rower->unkB0.x = in->x << 12;
                    rower->unkB0.y = in->y << 12;
                    rower->unkB0.z = 0;
                    rower->unkBC = rower->unkB0;
                }
            } else if (work->counts[i].unk4 != 0) {
                if (rower->unkAC < 0xFF) {
                    rower->unkAC++;
                } else {
                    work->unk3C2 = 1;
                }
                if (work->unk3B0[i] == 0) {
                    continue;
                }
                rower->unkBC.x = in->x << 12;
                rower->unkBC.y = in->y << 12;
            } else {
                if (work->unk3B0[i] != 0) {
                    if (rower->unkAC <= 30) {
                        rower->unkAA = 1;
                    }
                    work->unk3B0[i] = 0;
                    work->unk3C2 = 0;
                }
                reset = TRUE;
            }
            if (rower->unkAA) {
                VecFx32 zero = { 0, 0, 0 };
                a = rower->subs[rower->subIdx].unk00;
                b = rower->subs[rower->subIdx].unk04;
                limit = ov96_021FF6DC(rower, rower->subIdx);
                scale = (a * b) / 8.0 * 4096.0;
                VEC_Subtract(&rower->unkBC, &rower->unkB0, &diff);
                if (diff.x < 0) {
                    if (diff.x < -0x10000) {
                        rower->unk9D = 1;
                        rower->unk9E = 1;
                        ov96_021E8228(data, rower->unkD0, rower->subIdx, 7, 1);
                    }
                    diff.x = 0;
                    diff.y = 0;
                    diff.z = 0;
                }
                VEC_MultAdd(scale, &diff, &zero, &diff);
                tmp = rower->unk8C;
                ov96_021FF72C(&tmp, &diff, &tmp);
                len = VEC_Mag(&tmp);
                if (len > 4096.0f * limit) {
                    VecFx32 zero2 = { 0, 0, 0 };
                    VEC_Normalize(&tmp, &tmp);
                    VEC_MultAdd(4096.0f * limit, &tmp, &zero2, &rower->unk8C);
                } else {
                    ov96_021FF72C(&rower->unk8C, &diff, &rower->unk8C);
                }
                mag = VEC_Mag(&rower->unk8C);
                if (mag >= (rower->subs[rower->subIdx].unk16 - 3) * FX32_ONE) {
                    ov96_021E8228(data, rower->unkD0, rower->subIdx, 6, 1);
                }
                rower->unkAA = 0;
            }
            if (reset) {
                rower->unkAC = 0;
                rower->unkB0.x = 0;
                rower->unkB0.y = 0;
                rower->unkB0.z = 0;
                rower->unkBC = rower->unkB0;
            }
        }
    }
    ov96_02200EF4(data, work->unk3DC, work->unk640);
    ov96_021FDE7C(data);
    if (work->unk640 == 0) {
        work->unk3C0 = TRUE;
    } else {
        work->unk3C0 = FALSE;
    }
    ov96_021FDA30(work, ov96_021E8A20(copy + 0x28));
}
#endif

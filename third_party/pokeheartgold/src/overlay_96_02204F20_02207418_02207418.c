#include "global.h"

#include "error_handling.h"
#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96hurdle_work.h"

void ov96_021E8228(PokeathlonCourseData *data, u32 participant, u32 slot, s32 kind, s32 value);
void ov96_021EAF78(void *elem, s32 x, s32 y, s32 *outX, s32 *outY, s32 *outRadius);
void ov96_021EB0A4(void *elem, s32 x, s32 y, s32 *outX, s32 *outY);
s32 ov96_02207A34(PokeathlonCourseData *data, Ov96HurdleRunner *a, Ov96HurdleRunner *b);
s32 ov96_02207418(PokeathlonCourseData *data, Ov96HurdleRunner *runners, VecFx32 *out);

s32 ov96_02207418(PokeathlonCourseData *data, Ov96HurdleRunner *runners, VecFx32 *out) {
    VecFx32 sp78;
    VecFx32 sp6C;
    VecFx32 sp60;
    VecFx32 sp54;
    VecFx32 sp48;
    VecFx32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    void *sp20;
    void *sp1C;
    s32 sp18;
    s32 sp14;
    VecFx32 *sp10;
    Ov96HurdleRunner *spC;
    PokeathlonCourseData *sp8;
    VecFx32 *temp_r0_3;
    VecFx32 *temp_r0_4;
    VecFx32 *temp_r1_2;
    VecFx32 *temp_r1_3;
    void *temp_r0;
    void *temp_r0_2;
    s32 temp_r1;
    s32 temp_r2;
    s32 i;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 j;
    Ov96HurdleRunner *rj;
    Ov96HurdleRunner *ri;
    sp8 = data;
    spC = runners;
    sp10 = out;
    sp18 = 0;
    sp78.z = 0;
    sp6C.z = 0;
    i = 0;
    ri = runners;
loop_1:
    temp_r1 = ri->unk_B1;

    if (ri->unk_AB == 0) {
        temp_r0 = (sp20 = ri->unk_00[temp_r1]);
        temp_r2 = ri->pos.x;
        temp_r3 = ri->pos.y;
        ov96_021EB0A4(temp_r0, temp_r2 / 0x1000, temp_r3 / 0x1000, &sp30, &sp2C);
        rj = spC;
        j = 0;
loop_4:
        if ((i != j) && (rj->unk_AB == 0)) {
            sp14 = sp30;
            temp_r0_2 = (sp1C = rj->unk_00[rj->unk_B1]);
            temp_r1 = rj->pos.x;
            temp_r3_2 = rj->pos.y;
            ov96_021EB0A4(temp_r0_2, temp_r1 / 0x1000, temp_r3_2 / 0x1000, &sp28, &sp24);
            ov96_021EAF78(sp1C, sp28 << 0xC, sp24 << 0xC, &sp6C.x, &sp6C.y, &sp34);
            ov96_021EAF78(sp20, sp14 << 0xC, sp2C << 0xC, &sp78.x, &sp78.y, &sp38);
            VEC_Subtract(&sp78, &sp6C, &sp60);
            if (VEC_Mag(&sp60) < ((sp34 + sp38) << 0xC)) {
                if (ri->unk_94[j] != 0) {
                    goto block_9;
                }
                if (ov96_02207A34(sp8, ri, rj) == 0) {
                    ri->active = 6;
                    rj->active = 6;
                }
                if (VEC_Mag(&ri->vel) > 0xB000) {
                    temp_r1_2 = (VecFx32 *)(&sp54);
                    temp_r1_2->x = 0;
                    temp_r1_2->y = 0;
                    temp_r1_2->z = 0;
                    temp_r0_3 = &ri->vel;
                    VEC_Normalize(temp_r0_3, temp_r0_3);
                    temp_r1_2 = &ri->vel;
                    VEC_MultAdd(0xB000, &ri->vel, &sp54, &ri->vel);
                }
                if (VEC_Mag(&rj->vel) > 0xB000) {
                    temp_r1_2 = (VecFx32 *)(&sp48);
                    temp_r1_2->x = 0;
                    temp_r1_2->y = 0;
                    temp_r1_2->z = 0;
                    temp_r0_4 = &rj->vel;
                    VEC_Normalize(temp_r0_4, temp_r0_4);
                    temp_r1_3 = &rj->vel;
                    VEC_MultAdd(0xB000, temp_r1_3, &sp48, &rj->vel);
                }
                if (ri->unk_94[j] != 0) {
                    GF_AssertFail();
                }
                if (rj->unk_94[i] != 0) {
                    GF_AssertFail();
                }
                ri->unk_94[j] = 1;
                rj->unk_94[i] = 1;
                if (sp18 == 0) {
                    temp_r1_2 = (VecFx32 *)(&sp3C);
                    temp_r1_2->x = 0;
                    temp_r1_2->y = 0;
                    temp_r1_2->z = 0;
                    sp18 = 1;
                    VEC_Subtract(&sp6C, &sp78, &sp3C);
                    VEC_Normalize(&sp3C, &sp3C);
                    VEC_MultAdd(sp38 << 0xC, &sp3C, &sp78, &sp3C);
                    *sp10 = sp3C;
                }
                ov96_021E8228(sp8, (u8)ri->unk_98, ri->unk_B1, 4, 1);
                ov96_021E8228(sp8, (u8)rj->unk_98, rj->unk_B1, 4, 1);
            } else {
                ri->unk_94[j] = 0;
                rj->unk_94[i] = 0;
                goto block_24;
            }
        } else {
block_9:
block_24:
            j += 1;

            rj++;
            if (j < 4) {
                goto loop_4;
            }
        }
    }
    i += 1;
    ri++;
    if (i < 4) {
        goto loop_1;
    }
    return sp18;
}

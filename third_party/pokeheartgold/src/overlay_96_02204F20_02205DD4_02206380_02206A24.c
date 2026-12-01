#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#if defined(SDK_PORT) || defined(NONMATCHING)
#include "overlay_96_ov96hurdle_work.h"
#endif

typedef struct UnkStruct_ov96_02206AC0_temp_r5 {
    u8 unk_0[0x46C];
    s32 unk_46C;
    void *unk_470;
    void *unk_474;
    u16 unk_478;
    u16 unk_47A;
} UnkStruct_ov96_02206AC0_temp_r5;

typedef struct UnkStruct_ov96_02206A24_temp_r5 {
    u8 unk_0[0x37C];
    s32 unk_37C;
    void *unk_380;
    u16 unk_384;
    u16 unk_386;
} UnkStruct_ov96_02206A24_temp_r5;

#if defined(SDK_PORT) || defined(NONMATCHING)
// PC form: the DS code walks the work area at its DS offsets (cells 0xC bytes from +0x37C, pairs 0x10 bytes from +0x46C); Ov96HurdleWork's
// cells[] / pairs[] hold pointers, so on the host those offsets and strides are wrong (SIGSEGV in ov96_021EB588, pa-later f15754).
void ov96_02206A24(Ov96HurdleWork *arg0, s32 arg1, s32 arg2);

void ov96_02206A24(Ov96HurdleWork *arg0, s32 arg1, s32 arg2) {
    VecFx32 spC;
    s32 temp_r6;
    s32 temp_r4;
    u8 var_r7;

    for (var_r7 = 0; var_r7 < 0x14U; var_r7++) {
        Ov96HurdleCell *cell = &arg0->cells[var_r7];

        if (cell->active == 0) {
            break;
        }
        temp_r6 = (cell->x - arg1) + 0x80;
        temp_r4 = (cell->y - arg2) + 0x60;
        spC.z = 0;
        spC.x = temp_r6 << 0xC;
        spC.y = temp_r4 << 0xC;
        ov96_021EB588(cell->sprite, &spC);
        if ((temp_r6 >= -0x20) && (temp_r6 <= 0x120) && (temp_r4 >= -0x20) && (temp_r4 <= 0xE0)) {
            ov96_021EB52C(cell->sprite, 1, 1);
        } else {
            ov96_021EB52C(cell->sprite, 1, 0);
        }
    }
}

void ov96_02206AC0(Ov96HurdleWork *arg0, s32 arg1, s32 arg2);

void ov96_02206AC0(Ov96HurdleWork *arg0, s32 arg1, s32 arg2) {
    VecFx32 spC;
    s32 temp_r6;
    s32 temp_r4;
    u8 var_r7;

    for (var_r7 = 0; var_r7 < 0xAU; var_r7++) {
        Ov96HurdleCellPair *pair = &arg0->pairs[var_r7];

        if (pair->active == 0) {
            break;
        }
        temp_r6 = (pair->x - arg1) + 0x80;
        temp_r4 = (pair->y - arg2) + 0x60;
        spC.z = 0;
        spC.x = temp_r6 << 0xC;
        spC.y = temp_r4 << 0xC;
        ov96_021EB588(pair->sprites[0], &spC);
        ov96_021EB588(pair->sprites[1], &spC);
        if ((temp_r6 >= -0x20) && (temp_r6 <= 0x120) && (temp_r4 >= -0x20) && (temp_r4 <= 0xE0)) {
            ov96_021EB52C(pair->sprites[0], 1, 1);
            ov96_021EB52C(pair->sprites[1], 1, 1);
        } else {
            ov96_021EB52C(pair->sprites[0], 1, 0);
            ov96_021EB52C(pair->sprites[1], 1, 0);
        }
    }
}
#else
void ov96_02206A24(void *arg0, s32 arg1, s32 arg2);

void ov96_02206A24(void *arg0, s32 arg1, s32 arg2) {
    VecFx32 spC;
    s32 sp8;
    s32 sp4;
    void *sp0;
    s32 temp_r6;
    s32 temp_r4;
    u8 var_r7;
    UnkStruct_ov96_02206A24_temp_r5 *temp_r5;

    sp0 = arg0;
    sp4 = arg1;
    sp8 = arg2;
    var_r7 = 0;
loop_1:
    temp_r5 = (void *)(sp0 + (var_r7 * 0xC));
    if (temp_r5->unk_37C != 0) {
        temp_r6 = (temp_r5->unk_384 - sp4) + 0x80;
        temp_r4 = (temp_r5->unk_386 - sp8) + 0x60;
        spC.z = 0;
        spC.x = temp_r6 << 0xC;
        spC.y = temp_r4 << 0xC;
        ov96_021EB588(temp_r5->unk_380, &spC);
        if ((temp_r6 >= -0x20) && (temp_r6 <= 0x120) && (temp_r4 >= -0x20) && (temp_r4 <= 0xE0)) {
            ov96_021EB52C(temp_r5->unk_380, 1, 1);
        } else {
            ov96_021EB52C(temp_r5->unk_380, 1, 0);
        }
        var_r7 += 1;
        if ((u32)var_r7 < 0x14U) {
            goto loop_1;
        }
    }
}

void ov96_02206AC0(void *arg0, s32 arg1, s32 arg2);

void ov96_02206AC0(void *arg0, s32 arg1, s32 arg2) {
    VecFx32 spC;
    s32 sp8;
    s32 sp4;
    void *sp0;
    s32 temp_r6;
    s32 temp_r4;
    u8 var_r7;
    UnkStruct_ov96_02206AC0_temp_r5 *temp_r5;

    sp0 = arg0;
    sp4 = arg1;
    sp8 = arg2;
    var_r7 = 0;
loop_1:
    temp_r5 = (void *)(sp0 + (var_r7 * 0x10));
    if (temp_r5->unk_46C != 0) {
        temp_r6 = (temp_r5->unk_478 - sp4) + 0x80;
        temp_r4 = (temp_r5->unk_47A - sp8) + 0x60;
        spC.z = 0;
        spC.x = temp_r6 << 0xC;
        spC.y = temp_r4 << 0xC;
        ov96_021EB588(temp_r5->unk_470, &spC);
        ov96_021EB588(temp_r5->unk_474, &spC);
        if ((temp_r6 >= -0x20) && (temp_r6 <= 0x120) && (temp_r4 >= -0x20) && (temp_r4 <= 0xE0)) {
            ov96_021EB52C(temp_r5->unk_470, 1, 1);
            ov96_021EB52C(temp_r5->unk_474, 1, 1);
        } else {
            ov96_021EB52C(temp_r5->unk_470, 1, 0);
            ov96_021EB52C(temp_r5->unk_474, 1, 0);
        }
        var_r7 += 1;
        if ((u32)var_r7 < 0xAU) {
            goto loop_1;
        }
    }
}
#endif

#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "math_util.h"
#include "overlay_96_pick_rec.h"

u32 ov96_021EDCEC(PokeathlonCourseData *param_1, u32 param_2, u32 param_3, u32 param_4);

u32 ov96_021EDCEC(PokeathlonCourseData *param_1, u32 param_2, u32 param_3, u32 param_4) {
    PokeathlonFieldData *pPVar1;
    pPVar1 = PokeathlonCourse_GetFieldData(param_1);
    if (param_3 >= 4) {
        GF_AssertFail();
    }
    if (param_4 >= 3) {
        GF_AssertFail();
    }
    switch (param_2) {
    case 0:
        return *((u32 *)((pPVar1[param_3].data + 4) + (param_4 * 0x20)));

    case 1:
        return *((u32 *)((pPVar1[param_3].data + 0xc) + (param_4 * 0x20)));

    case 2:
        return *((u32 *)(pPVar1[param_3].data + (param_4 * 0x20)));

    case 3:
        return *((u32 *)((pPVar1[param_3].data + 0x14) + (param_4 * 0x20)));

    default:
        GF_AssertFail();
        GF_AssertFail();
        return 0;
    }
}

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov96_021ED954(PokeathlonCourseData *arg0, s32 arg1);
s32 ov96_021ED9CC(PokeathlonCourseData *arg0);
void *ov96_021E8A20(void *ptr);
void ov96_021EDA58(PokeathlonCourseData *data);

void ov96_021EDA58(PokeathlonCourseData *data) {
    Ov96PickRec *rec;
    PokeathlonFieldData *fieldData;
    PokeathlonFieldData *row;
    s32 maxVal;
    u32 maxField;
    u32 mode;
    s32 i;
    s32 j;
    s32 v;
    s32 bit;

    fieldData = PokeathlonCourse_GetFieldData(data);
    rec = ov96_021E8A20(PokeathlonCourse_GetDataCopyArea(data) + 0x28);
    rec->emptyFlags = 0;
    rec->maxFlags = 0;
    rec->topFlags = 0;
    for (i = 0; i < 4; i++) {
        rec->unk_00[i] = ov96_021ED954(data, (u8)i);
    }
    rec->mode = ov96_021ED9CC(data);
    maxVal = 0;
    maxField = 0;
    mode = rec->mode;
    row = fieldData;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (mode != 4) {
                v = ov96_021EDCEC(data, (u8)mode, (u8)i, (u8)j);
                if (maxVal < v) {
                    maxVal = v;
                }
            }
            if (maxField < row->entries[j].unk_08) {
                maxField = row->entries[j].unk_08;
            }
        }
        row++;
    }
    row = fieldData;
    bit = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            u8 idx = bit + j;
            if (row->entries[j].unk_00 == 0 && row->entries[j].unk_10 == 0 && row->entries[j].unk_1C == 0) {
                rec->emptyFlags += 1 << idx;
            }
            if (maxField == row->entries[j].unk_08) {
                rec->topFlags += 1 << idx;
            }
            if (mode != 4) {
                v = ov96_021EDCEC(data, (u8)mode, (u8)i, (u8)j);
                if (v > maxVal) {
                    GF_AssertFail();
                }
                if (maxVal == v) {
                    rec->maxFlags += 1 << idx;
                }
            }
        }
        bit += 3;
        row++;
    }
    rec->maxValue = maxVal;
    j = MTRandom() & 3;
    for (i = 0; i < 4; i++) {
        rec->order[j] = i;
        j = (j + 1) % 4;
    }
}
#endif

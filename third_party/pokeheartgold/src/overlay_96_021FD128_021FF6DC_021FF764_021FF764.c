#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96_rower_work.h"
#include "overlay_96_sprite_res_man.h"

void ov96_021E8228(void *ctx, u32 param_2, u32 param_3, u32 param_4, u32 param_5);

u32 ov96_021FF764(void *param_1, Ov96Rower *param_2, VecFx32 *param_3);

u32 ov96_021FF764(void *param_1, Ov96Rower *param_2, VecFx32 *param_3) {
    Ov96Rower *entryI;
    Ov96Rower *entryJ;
    void *objI;
    void *objJ;
    u32 result;
    u32 savedId;
    s32 xIOriginal;
    s32 i;
    u32 idI;
    s32 j;
    s32 radiusI;
    s32 radiusJ;
    s32 xI;
    s32 yI;
    s32 xJ;
    VecFx32 posI;
    VecFx32 posJ;
    VecFx32 diff;
    s32 yJ;

    result = 0;
    posI.z = 0;
    posJ.z = 0;
    i = 0;
    entryI = param_2;
    do {
        idI = entryI->subIdx;
        if (entryI->unk9D != 0 || entryI->unkA9 != 0) {
            goto next_i;
        }
        objI = entryI->unk00[entryI->subIdx];
        ov96_021EB0A4(objI, entryI->pos.x / 4096, entryI->pos.y / 4096, &xI, &yI);
        entryJ = param_2;
        for (j = 0; j < 4; j++, entryJ++) {
            s32 curX;

            if (i == j) {
                continue;
            }
            if (entryJ->unk9D != 0) {
                continue;
            }
            curX = xI;
            objJ = entryJ->unk00[entryJ->subIdx];
            ov96_021EB0A4(objJ, entryJ->pos.x / 4096, entryJ->pos.y / 4096, &xJ, &yJ);
            xIOriginal = entryI->pos.x;
            if ((double)xIOriginal > 3145728.0 && entryJ->pos.x < 0x100000) {
                xJ += 1024.0;
            } else if ((double)entryJ->pos.x > 3145728.0 && xIOriginal < 0x100000) {
                curX += 1024.0;
            }
            ov96_021EAF78(objJ, xJ << 12, yJ << 12, &posJ.x, &posJ.y, &radiusJ);
            ov96_021EAF78(objI, curX << 12, yI << 12, &posI.x, &posI.y, &radiusI);
            VEC_Subtract(&posJ, &posI, &diff);
            if (VEC_Mag(&diff) < (radiusJ + radiusI) * 4096) {
                if (entryI->unk98[j] == 0) {
                    VecFx32 zero = { 0, 0, 0 };

                    if (VEC_DotProduct(&diff, &entryI->unk8C) > 0) {
                        if (VEC_Mag(&entryI->unk8C) != 0) {
                            savedId = entryI->subIdx;
                            VEC_MultAdd((s32)(4096.0f * entryI->subs[savedId].unk08), &entryI->unk8C, &zero, &entryJ->unk8C);
                            if (VEC_Mag(&entryJ->unk8C) > 0xB000) {
                                VecFx32 zero2 = { 0, 0, 0 };

                                VEC_Normalize(&entryJ->unk8C, &entryJ->unk8C);
                                VEC_MultAdd(0xB000, &entryJ->unk8C, &zero2, &entryJ->unk8C);
                            }
                        }
                        {
#if defined(SDK_PORT) || defined(NONMATCHING)
                            Ov96RowerSub *record = &entryJ->subs[idI];

                            if (record->unk18 == 1) {
                                record->unk0C = 0.0f;
                                record->unk18 = 2;
                                entryJ->unkA4 = record->unk17;
#else
                            u8 *record = ((u8 *)(entryJ) + 0x1c * (idI));

                            if (record[0x30] == 1) {
                                *(u32 *)(record + 0x24) = 0;
                                record[0x30] = 2;
                                entryJ->unkA4 = record[0x2F];
#endif
                                ov96_021E8228(param_1, entryJ->unkD0, entryJ->subIdx, 1, 1);
                            }
                        }
                        {
                            VecFx32 zero3 = { 0, 0, 0 };

                            entryI->unk8C = zero3;
                        }
                        {
#if defined(SDK_PORT) || defined(NONMATCHING)
                            Ov96RowerSub *record = &entryI->subs[savedId];

                            if (record->unk18 == 1) {
                                record->unk0C = 0.0f;
                                record->unk18 = 2;
                                entryI->unkA4 = record->unk17;
#else
                            u8 *record = ((u8 *)(entryI) + 0x1c * (savedId));

                            if (record[0x30] == 1) {
                                *(u32 *)(record + 0x24) = 0;
                                record[0x30] = 2;
                                entryI->unkA4 = record[0x2F];
#endif
                                ov96_021E8228(param_1, entryI->unkD0, entryI->subIdx, 1, 1);
                            }
                        }
                        if (entryI->unk98[j] != 0) {
                            GF_AssertFail();
                        }
                        if (entryJ->unk98[i] != 0) {
                            GF_AssertFail();
                        }
                        entryJ->unk98[j] = 1;
                        entryI->unk98[i] = 1;
                        if (result == 0) {
                            VecFx32 out = { 0, 0, 0 };

                            result = 1;
                            VEC_Subtract(&posJ, &posI, &out);
                            VEC_Normalize(&out, &out);
                            VEC_MultAdd(radiusI << 12, &out, &posI, &out);
                            if ((double)out.x >= 4194304.0) {
                                out.x = (s32)((double)out.x - 4194304.0);
                            }
                            *param_3 = out;
                        }
                        entryJ->unkA9 = 6;
                        entryI->unkA9 = 0x12;
                        ov96_021E8228(param_1, entryJ->unkD0, entryJ->subIdx, 4, 1);
                        ov96_021E8228(param_1, entryI->unkD0, entryI->subIdx, 4, 1);
                        break;
                    }
                }
            } else {
                entryI->unk98[j] = 0;
                entryJ->unk98[i] = 0;
            }
        }
next_i:
        entryI++;
        i++;
    } while (i < 4);
    return result;
}

#include <nitro.h>
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02240B5C.h"

void ov12_0223FCAC(int param0, int param1, u32 param2, u32 param3, const UnkStruct_ov12_02240B5C_2 *param4, UnkStruct_ov12_02230A98_5 *param5, const UnkStruct_ov12_02230A98_5 *param6, int param7, int param8, int param9);
void ov12_0223F56C(void *param0, const UnkStruct_ov12_02230A98_5 *param1);
u16 Contest_GetSeededRNGNext(u32 seed, u32 *destRNGVal);
int ov12_0223FB80(int param0);
int ov12_0223FBB4(int param0);
int ov12_02240A10(int contestRank, int param1, int param2, int param3);
int ov12_02240A74(int contestRank, int param1, int param2, int param3, int param4, int param5);

/* Platinum ov17_0224EDE0 (D/P: no param0->unk_A3C.unk_2F argument) */
void ov12_02240B5C(UnkStruct_ov12_02230A98 *param0, UnkStruct_ov12_02240B5C *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov12_02240B5C_1 *param5, void *param6)
{
    UnkStruct_ov12_02230A98_5 v0;
    u32 v1 = param4 / 2;

    if ((param1->unk_38 != 0) || (param1->unk_36 >= param5->unk_05)) {
        return;
    }

    if (param1->unk_34 > 0) {
        param1->unk_34--;
        return;
    }

    {
        int v2;

        for (v2 = 0; v2 < 8; v2++) {
            if (param1->unk_00_val1.unk_28[v2] == 1) {
                break;
            }
        }

        if (v2 >= 8) {
            return;
        }

        if (param1->unk_00_val1.unk_00[v2] <= param2) {
            ov12_0223FCAC(param1->unk_37, param1->unk_00_val1.unk_20[v2], param2, param4, &param5->unk_08, &v0, NULL, param1->unk_38, param1->unk_36, param5->unk_05);
            ov12_0223F56C(param6, &v0);

            param1->unk_00_val1.unk_28[v2] = 0;
            param1->unk_36++;
            param1->unk_34 = param4 / 10000 - 2;
        }
    }
}
/* Platinum ov17_0224EE90 (D/P: judge reaction calcs take no contest type / unk_2F / unk_1B26) */
void ov12_02240C00(UnkStruct_ov12_02230A98 *param0, UnkStruct_ov12_02240B5C *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov12_02240B5C_1 *param5, void *param6)
{
    UnkStruct_ov12_02230A98_5 v0;
    UnkStruct_ov12_02230A98_5 *v1;
    u32 v2, v3;

    v2 = param4 / 2;

    if ((param1->unk_38 == 0) || (param1->unk_36 >= param5->unk_05) || (param0->unk_1B98[param1->unk_36].unk_08_2 == 0)) {
        return;
    }

    if (param1->unk_34 > 0) {
        param1->unk_34--;
        return;
    }

    v1 = &param0->unk_1B98[param1->unk_36];
    v3 = param2 - param3 / 2;

    if (param1->unk_00_val2.unk_05 == 0) {
        u32 v4;
        s32 v5;
        int v6, v7;
        int v8, v9, v10;

        if (param1->unk_36 == 0) {
            v10 = -1;
            v9 = 0;
        } else {
            v10 = param0->unk_1B98[param1->unk_36 - 1].unk_06;
            v9 = param0->unk_1B98[param1->unk_36 - 1].unk_03;
        }

        v6 = ov12_02240A10(param0->unk_00->unk_120, param1->unk_39, v1->unk_06, v10);
        v7 = ov12_02240A74(param0->unk_00->unk_120, param1->unk_39, v1->unk_06, v10, v1->unk_03, v9);
        v4 = (v1->unk_06 * v2 + 10000 / 2) / 10000;
        v5 = (Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % (2 + v6)) - (1 + v6 / 2);

        if (v5 + (s32)v4 < 0) {
            v4 = 0;
        } else {
            v4 += v5;
        }

        if ((Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % 100) < (0 + v6 + v7)) {
            do {
                v8 = 0 + (Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % 4);
            } while (ov12_0223FB80(v8) == v1->unk_03);
        } else {
            v8 = ov12_0223FBB4(v1->unk_03);
        }

        param1->unk_00_val2.unk_00 = v4;
        param1->unk_00_val2.unk_04 = v8;
        param1->unk_00_val2.unk_05 = 1;
    }

    {
        if (param1->unk_00_val2.unk_00 <= v3) {
            ov12_0223FCAC(param1->unk_37, param1->unk_00_val2.unk_04, param2, param4, &param5->unk_08, &v0, param0->unk_1B98, param1->unk_38, param1->unk_36, param5->unk_05);
            ov12_0223F56C(param6, &v0);

            param1->unk_00_val2.unk_05 = 0;
            param1->unk_36++;
            param1->unk_34 = param4 / 10000 - 2;
        }
    }
}

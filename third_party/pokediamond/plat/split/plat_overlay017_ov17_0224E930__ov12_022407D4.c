#define Unk_ov17_02254A84 ov12_022464C4
#define ov17_0224EBE0 ov12_022409CC
#include "pch/global_pch.h"
#include "overlay017/ov17_0224E930.h"

#include <nitro.h>
#include <string.h>

#include "generated/pokemon_contest_ranks.h"
#include "generated/pokemon_contest_types.h"

#include "overlay017/ov17_0223DAD0.h"
#include "overlay017/ov17_0224CFB8.h"
#include "overlay017/struct_ov17_0224D69C.h"
#include "overlay017/struct_ov17_0224DF54.h"
#include "overlay017/struct_ov17_0224E958.h"
#include "overlay017/struct_ov17_0224EDE0.h"
#include "overlay017/struct_ov17_02253084.h"

#include "contest.h"

static int ov17_0224EBE0(int contestRank, int param1);
static int ov17_0224EC24(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6);
static int ov17_0224ECC4(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6, int param7);
static void ov17_0224EDE0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);
static void ov17_0224EE90(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);

extern __attribute__((aligned(4))) const s8 Unk_ov17_02254A80[4];

extern __attribute__((aligned(4))) const u8 Unk_ov17_02254A84[4];










void ov12_022407D4(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3)
{
    int v0, v1, v2, v3, v4;
    u8 v5[(16 * 2) / 2];
    s32 v7;
    int v8;
    u32 v9;

    v9 = (param3 / 4 + 10000 / 2) / 10000;

    switch (param0->unk_00->unk_00.contestRank) {
    case CONTEST_RANK_NORMAL:
    case CONTEST_RANK_GREAT:
        v8 = 0;
        v1 = (16 * 2) / 2 / 2;
        break;
    default:
        v8 = 1;
        v1 = (16 * 2) / 2;
        param3 = param3 / 2;
        break;
    }

    for (v0 = 0; v0 < (16 * 2) / 2; v0++) {
        v5[v0] = 0;
    }

    v3 = 0;

    while (TRUE) {
        v2 = Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % v1;

        if (v2 == 0) {
            continue;
        }

        if (v5[v2] == 0) {
            if (v8 == 1) {
                if ((v2 == v1 - 1) && ((v5[v2 - 1]) == 1)) {
                    continue;
                } else if ((v5[v2 - 1] == 1) || (v5[v2 + 1] == 1)) {
                    continue;
                }

                if ((v2 & 1) && ((Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) & 0xff) < 128)) {
                    continue;
                }
            }

            v5[v2] = 1;
            v3++;

            if (v3 >= param0->unk_A3C.unk_2E) {
                break;
            }
        }
    }

    v3 = 0;

    for (v0 = 0; v0 < (16 * 2) / 2; v0++) {
        if (v5[v0] == 1) {
            param1->unk_00_val1.unk_00[v3] = (v0 * param3 + 10000 / 2) / 10000;
            v3++;
        }
    }

    v4 = ov17_0224EBE0(param0->unk_00->unk_00.contestRank, param1->unk_39);

    for (v0 = 0; v0 < param0->unk_A3C.unk_2E; v0++) {
        s32 v11;

        v11 = param1->unk_00_val1.unk_00[v0] + (Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % (2 + v4)) - (1 + v4 / 2);

        if (v11 < 0) {
            v11 = 0;
        }

        if (v11 - param1->unk_00_val1.unk_00[v0] >= v9) {
            v11 = param1->unk_00_val1.unk_00[v0] + v9 - 1;
        }

        param1->unk_00_val1.unk_00[v0] = v11;
        param1->unk_00_val1.unk_28[v0] = 1;
    }

    {
        int v12;

        v12 = Unk_ov17_02254A84[param0->unk_00->unk_00.contestRank];
        param1->unk_00_val1.unk_20[0] = 0 + (Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % 4);

        for (v0 = 1; v0 < param0->unk_A3C.unk_2E; v0++) {
            if ((v0 < param0->unk_A3C.unk_2E - 1) && (v12 > Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % 100)) {
                param1->unk_00_val1.unk_20[v0] = param1->unk_00_val1.unk_20[v0 - 1];
            } else {
                param1->unk_00_val1.unk_20[v0] = 0 + (Contest_GetSeededRNGNext(param1->unk_30, &param1->unk_30) % 4);
            }
        }
    }
}


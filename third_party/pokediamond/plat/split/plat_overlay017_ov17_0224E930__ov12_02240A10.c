#define ErrorHandling_AssertFail GF_AssertFail
#define Unk_ov17_02254A80 ov12_022464C0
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
static int ov17_0224ECC4(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6, int param7);
static void ov17_0224EDE0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);
static void ov17_0224EE90(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);

extern __attribute__((aligned(4))) const s8 Unk_ov17_02254A80[4];

extern __attribute__((aligned(4))) const u8 Unk_ov17_02254A84[4];










int ov12_02240A10(int contestRank, int param2, int param3, int param4)
{
    int v0 = 0;

    GF_ASSERT(NELEMS(Unk_ov17_02254A80) > param2);

    if (param4 != -1) {
        if ((param3 & 1) != (param4 & 1)) {
            v0 += 3;
        }

        if (param3 - param4 <= 2 * 2) {
            v0--;
        }

        if (param3 - param4 >= 4 * 2) {
            v0 += 3;
        }
    }

    v0 = Unk_ov17_02254A80[param2];

    switch (contestRank) {
    case CONTEST_RANK_NORMAL:
        v0 *= 2;
        break;
    case CONTEST_RANK_GREAT:
        v0 *= 2;
        break;
    case CONTEST_RANK_ULTRA:
        v0 += v0 / 2;
        break;
    case CONTEST_RANK_MASTER:
    default:
        break;
    }

    if (v0 < 0) {
        v0 = 0;
    }

    return v0;
}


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

int ov17_0224EBE0(int contestRank, int param1);
int ov17_0224EC24(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6);
int ov17_0224ECC4(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6, int param7);
void ov17_0224EDE0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);
void ov17_0224EE90(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);

extern __attribute__((aligned(4))) const s8 Unk_ov17_02254A80[4];

extern __attribute__((aligned(4))) const u8 Unk_ov17_02254A84[4];

void ov17_0224E930(UnkStruct_ov17_0224E958 *param0, int contestantID, int param2, u32 param3, int param4);

void ov17_0224E958(UnkStruct_ov17_0224E958 *param0);

void ov17_0224E990(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3);

int ov17_0224EBE0(int contestRank, int param1)
{
    int v0;

    GF_ASSERT(NELEMS(Unk_ov17_02254A80) > param1);
    v0 = Unk_ov17_02254A80[param1];

    switch (contestRank) {
    case CONTEST_RANK_NORMAL:
        v0 *= 2;
        break;
    case CONTEST_RANK_GREAT:
        break;
    case CONTEST_RANK_ULTRA:
        v0 /= 2;
        break;
    case CONTEST_RANK_MASTER:
    default:
        v0 /= 3;
        break;
    }

    return v0;
}

int ov17_0224EC24(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6);

int ov17_0224ECC4(int contestRank, int contestType, int param2, int param3, int param4, int param5, int param6, int param7);

void ov17_0224ED8C(int param0, UnkStruct_ov17_0224DF54 *param1, UnkStruct_ov17_0224E958 *param2, u32 param3, u32 param4, u32 param5, const UnkStruct_ov17_02253084 *param6, UnkStruct_ov17_0224D69C *param7);

void ov17_0224EDE0(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);

void ov17_0224EE90(UnkStruct_ov17_0224DF54 *param0, UnkStruct_ov17_0224E958 *param1, u32 param2, u32 param3, u32 param4, const UnkStruct_ov17_02253084 *param5, UnkStruct_ov17_0224D69C *param6);

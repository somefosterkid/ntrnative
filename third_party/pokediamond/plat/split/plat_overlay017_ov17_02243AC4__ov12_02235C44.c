#include "overlay017/ov17_02243AC4.h"

#include <nitro.h>
#include <string.h>

#include "generated/pokemon_contest_types.h"

#include "overlay017/struct_ov17_022472F8.h"

#include "move_table.h"

extern __attribute__((aligned(4))) const s8 Unk_ov17_022539C8[CONTEST_TYPE_MAX][CONTEST_TYPE_MAX];

int ov17_02243AC4(UnkStruct_ov17_022472F8 *param0, int param1);

int ov17_02243AE4(int param0);

int ov17_02243AF0(int contestType, int moveID, int unused1, int unused2)
{
    int moveContestType;
    int v1;

    moveContestType = MoveTable_LoadParam(moveID, MOVEATTRIBUTE_CONTEST_TYPE);
    v1 = Unk_ov17_022539C8[contestType][moveContestType];

    return v1;
}

extern __attribute__((aligned(4))) const s16 Unk_ov17_022539B0[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022539C0[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022539B8[4];

void ov17_02243B0C(UnkStruct_ov17_022472F8 *param0)
{
    int v0, v1, v2;
    s16 v3[4];
    u8 v4[4];
    u8 v5[4];

    for (v0 = 0; v0 < 4; v0++) {
        v3[v0] = param0->unk_1A[v0];
        v4[v0] = v0;

        for (v1 = 0; v1 < 4; v1++) {
            if (v0 == param0->unk_01[v1]) {
                v5[v0] = v1;
                break;
            }
        }
    }

    {
        for (v0 = 0; v0 < 4; v0++) {
            switch (param0->unk_30.unk_00[v0].unk_28_4) {
            case 0:
            default:
                break;
            case 1:
                v3[v0] = Unk_ov17_022539C0[param0->unk_30.unk_00[v0].unk_28_6];
                break;
            case 2:
                v3[v0] = Unk_ov17_022539B0[param0->unk_30.unk_00[v0].unk_28_6];
                break;
            case 3:
                v3[v0] = Unk_ov17_022539B8[param0->unk_30.unk_00[v0].unk_28_6];
                break;
            }
        }
    }

    for (v0 = 0; v0 < 4 - 1; v0++) {
        for (v1 = 4 - 1; v1 > v0; v1--) {
            if ((v3[v1 - 1] > v3[v1]) || ((v3[v1 - 1] == v3[v1]) && (v5[v1 - 1] < v5[v1]))) {
                v2 = v3[v1];
                v3[v1] = v3[v1 - 1];
                v3[v1 - 1] = v2;

                v2 = v4[v1];
                v4[v1] = v4[v1 - 1];
                v4[v1 - 1] = v2;

                v2 = v5[v1];
                v5[v1] = v5[v1 - 1];
                v5[v1 - 1] = v2;
            }
        }
    }

    for (v0 = 0; v0 < 4; v0++) {
        param0->unk_01[v0] = v4[v0];
    }
}

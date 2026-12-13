#include "overlay017/ov17_02243AC4.h"

#include <nitro.h>
#include <string.h>

#include "generated/pokemon_contest_types.h"

#include "overlay017/struct_ov17_022472F8.h"

#include "move_table.h"

extern __attribute__((aligned(4))) const s8 Unk_ov17_022539C8[CONTEST_TYPE_MAX][CONTEST_TYPE_MAX];

int ov17_02243AC4(UnkStruct_ov17_022472F8 *param0, int param1)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param0->unk_0E[v0] == param0->unk_0E[param1]) {
            v1++;
        }
    }

    v1--;
    return v1;
}

int ov17_02243AE4(int param0);

int ov17_02243AF0(int contestType, int moveID, int unused1, int unused2);

extern __attribute__((aligned(4))) const s16 Unk_ov17_022539B0[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022539C0[4];

extern __attribute__((aligned(4))) const s16 Unk_ov17_022539B8[4];

void ov17_02243B0C(UnkStruct_ov17_022472F8 *param0);

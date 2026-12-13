#include <nitro.h>
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02238FAC.h"

int ov12_02235C44(int contestType, int moveID, int unused1, int unused2);
void ov12_0223805C(UnkStruct_ov12_02238FAC *param0, u8 param1, int param2, int param3, int param4, int param5, int param6);

/* Platinum ov17_02246CDC: both this and the previous performer used a move of the contest type -> +30 */
int ov12_02238E24(UnkStruct_ov12_02238E24 *param0, UnkStruct_ov12_02238FAC *param1, int param2, int param3, int param4)
{
    int v0, v1, v2;

    if (param4 == 0) {
        return 0;
    }

    v0 = param0->unk_231[param4 - 1];

    if ((param1[param3].unk_28_1 != 0) || (param1[v0].unk_28_1 != 0)) {
        return 0;
    }

    v1 = ov12_02235C44(param0->unk_00->unk_11F, param1[param3].unk_00, param1[param3].unk_03, param0->unk_00->unk_11E);
    v2 = ov12_02235C44(param0->unk_00->unk_11F, param1[v0].unk_00, param1[v0].unk_03, param0->unk_00->unk_11E);

    if ((v2 > 0) && (v1 > 0)) {
        param1[param3].unk_1E += (10 * 3);
        ov12_0223805C(&param1[param3], param1[param3].unk_02, 0, param3, v0, 30000, 30000);
        return 1;
    }

    return 0;
}

#include "../notwin/ov12_02230A98.h"

int ov12_02241050(void *param0, UnkStruct_ov12_02230A98 *param1, int param2, void *param3);
int ov12_022411F4(void *param0, int param1, int param2, int param3);

int ov12_02231248(UnkStruct_ov12_02230A98 *param0, UnkStruct_ov12_02230A98_2 *param1)
{
    UnkStruct_ov12_02230A98_3 v0;
    int v1;

    switch (param1->unk_00) {
    case 0:
        param1->unk_00++;
    case 1:
        for (v1 = 0; v1 < 4; v1++) {
            v0.unk_00[v1] = param0->unk_00->unk_172[v1];
        }

        if (ov12_02241050(param0->unk_1158, param0, 4, &v0) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        if (ov12_022411F4(param0->unk_1158, param0->unk_00->unk_127, param0->unk_00->unk_123, param0->unk_00->unk_11C) == 1) {
            return 3;
        }
        break;
    }

    return 0;
}

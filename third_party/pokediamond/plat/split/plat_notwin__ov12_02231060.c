#include "../notwin/ov12_02230A98.h"

int ov12_02241050(void *param0, UnkStruct_ov12_02230A98 *param1, int param2, void *param3);
int ov12_022411F4(void *param0, int param1, int param2, int param3);

int ov12_02231060(UnkStruct_ov12_02230A98 *param0, UnkStruct_ov12_02230A98_2 *param1)
{
    switch (param1->unk_00) {
    case 0:
        if (ov12_02241050(param0->unk_1158, param0, 12, param0->unk_B00) == 1) {
            param1->unk_00++;
        }
        break;
    case 1:
        if (ov12_022411F4(param0->unk_1158, param0->unk_00->unk_127, param0->unk_00->unk_123, param0->unk_00->unk_11C) == 1) {
            param1->unk_00++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}

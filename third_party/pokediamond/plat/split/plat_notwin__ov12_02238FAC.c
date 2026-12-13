#include "../notwin/ov12_02238FAC.h"

void ov12_0223805C(UnkStruct_ov12_02238FAC *param0, u8 param1, int param2, int param3, int param4, int param5, int param6);

BOOL ov12_02238FAC(void *param0, UnkStruct_ov12_02238FAC *param1, int param2, int param3)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (i != param3 && param1[i].unk_1A < param1[param3].unk_1C) {
            break;
        }
    }

    if (i != 4) {
        return FALSE;
    }

    param1[param3].unk_1E += 30;
    ov12_0223805C(&param1[param3], param1[param3].unk_02, 0, param3, 30000, 30000, 30000);
    return TRUE;
}

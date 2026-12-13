#include "../notwin/ov12_02230A98.h"

void ov12_0223E788(UnkStruct_ov12_02230A98 *param0, UnkStruct_ov12_02230A98_5 *param1);

void ov12_0223E7D4(UnkStruct_ov12_02230A98 *param0, u32 param1)
{
    int v0;
    u32 v1;
    u32 v2 = param0->unk_AD0.unk_18 >> 1;

    for (v0 = 0; v0 < 8; v0++) {
        if (param0->unk_1B98[v0].unk_08_2 == 1) {
            v1 = (param0->unk_1B98[v0].unk_06 + 16) * v2;
            CP_SetDiv32_32(v1, 10000);
            v1 = CP_GetDivResult32();

            if (v1 == param1) {
                ov12_0223E788(param0, &param0->unk_1B98[v0]);
                return;
            }
        }
    }
}

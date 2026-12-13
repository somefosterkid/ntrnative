#include <nitro.h>
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_02240B5C.h"

int ov12_0223FB80(int param0);
void ov12_0223FC3C(u32 param0, u32 param1, u32 *param2, u32 *param3);
void ov12_0223FBE8(u32 param0, const UnkStruct_ov12_02240B5C_2 *param1, u8 *param2, u8 *param3);

/* Platinum ov17_0224DE54 (D/P: fixed 0x10 timing offset instead of ov17_0223F0BC(param10, 4) / 2) */
void ov12_0223FCAC(int param0, int param1, u32 param2, u32 param3, const UnkStruct_ov12_02240B5C_2 *param4, UnkStruct_ov12_02230A98_5 *param5, const UnkStruct_ov12_02230A98_5 *param6, int param7, int param8, int param9)
{
    int v0;
    u8 v2, v3;
    u32 v4, v5, v6;
    u32 v7, v8 = 0;

    v0 = ov12_0223FB80(param1);

    ov12_0223FC3C(param2, param3, &v4, &v5);

    if (param6 != NULL) {
        v6 = v5 - 0x10;

        for (v7 = 0; v7 < 8; v7++) {
            if ((param6[v7].unk_08_2 == 1) && (param6[v7].unk_06 == v6)) {
                break;
            }
        }

        if (v7 == 8) {
            v4 = 0xff;
        }
    }

    ov12_0223FBE8(v4, param4, &v2, &v3);

    if ((param6 != NULL) && (v7 != 8)) {
        switch (v2) {
        case 0:
        case 1:
            if (param6[v7].unk_03 != v0) {
                v4 = 0xff;
                v3 = 4;
                v2 = 2;
                v8 = 1;
            }
            break;
        }
    }

    param5->unk_02 = param0;
    param5->unk_00 = param2;
    param5->unk_03 = v0;
    param5->unk_04 = v2;
    param5->unk_05 = v3;
    param5->unk_06 = v5;
    param5->unk_07 = param7;
    param5->unk_08_0 = (param8 >= param9 - 1) ? 1 : 0;
    param5->unk_08_1 = v8;
    param5->unk_08_2 = 1;
}

/* ov12_0223DF18: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov12_0222D5C0.h"
#include "nitro/fx/fx_const.h"

typedef struct UnkStruct_ov12_0223DF18_1 {
    void *unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_ov12_0223DF18_1;
typedef struct UnkStruct_ov12_0223DF18 {
    UnkStruct_ov12_02230A98 *unk_00;
    void *unk_04[2]; // (pointers: UnkStruct_ov17_0224BE50)
    UnkStruct_ov12_0223DF18_1 *unk_0C;
    s32 unk_10;
    u32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A[0x20 - 0x1A];
    u32 unk_20;
    u8 unk_24_0 : 1;
    u8 unk_24_1 : 1;
    u8 unk_24_2 : 1;
    u8 unk_24_3 : 1;
    u8 unk_24_4 : 4;
} UnkStruct_ov12_0223DF18;

extern const s16 ov12_022461F4[][3];
void ov17_021DD620(void *param0, int param1, int param2);
s32 Cos(u16 angle);

void ov12_0223DF18(UnkStruct_ov12_0223DF18 *param0)
{
    u32 v0;
    s32 v1, v2;
    u64 v3, v4;

    v0 = param0->unk_14;
    v3 = (s64)param0->unk_00->unk_1138 * 10000;
    v3 %= param0->unk_00->unk_AD0.unk_18 * 2;
    v4 = (u64)((s64)v3 * 360) / (param0->unk_00->unk_AD0.unk_18 * 2);
    v4 <<= 8;

    param0->unk_14 = v4;

    if (param0->unk_24_1 > 0) {
        return;
    }

    if (param0->unk_24_3 == 1) {
        v0 = v4;
        param0->unk_24_3 = 0;
    }

    if (param0->unk_24_2 == 1) {
        u32 v5;
        u32 v6, v7;

        if (v0 > v4) {
            v5 = v0 + v4;
        } else {
            v5 = v4;
        }

        v6 = param0->unk_20;
        v7 = v0;

        if ((param0->unk_20 == v4) || ((v7 <= v6) && (v6 <= v5))) {
            param0->unk_24_2 = 0;
        } else {
            return;
        }
    }

    if (param0->unk_24_0 == 1) {
        if ((v4 == 0) || (v0 > v4)) {
            v4 = 0;
            param0->unk_24_0 = 0;
            param0->unk_24_1 = 1;
            param0->unk_20 = v4;
        }
    }

    v2 = (param0->unk_19 == 0) ? 3 : 3;
    v1 = Cos(param0->unk_14 >> 8) * v2 / FX32_ONE;

    param0->unk_0C->unk_04 = v1 + ov12_022461F4[param0->unk_19][0] - v2;
    ov17_021DD620(param0->unk_0C->unk_00, param0->unk_0C->unk_04, param0->unk_0C->unk_08);
}

#include <stdint.h>

#include "global.h"

#include "overlay_74_wifi_state.h"

WMParentParam *ov74_02231054(void);

UnkStruct_ov97_0223222C *ov74_0223105C(void);

UnkStruct_ov97_02232AC8 *ov74_02231184(void);

s32 ov74_02230A74(void);

s32 ov74_02230A7C(void);

s32 ov74_02230A14(void);

void ov74_02231194(void);

void ov74_02230A84(UnkStruct_ov97_02232E38 *param0, u8 *param1);

void ov74_02230A84(UnkStruct_ov97_02232E38 *param0, u8 *param1) {
    WMParentParam *v0 = ov74_02231054();
    UnkStruct_ov97_0223222C *v1 = ov74_0223105C();
    void *v2 = param1;
    u32 v3 = (u32)((uintptr_t)param1 & 0x1F);

    if (v3) {
        v3 = 0x20 - (u32)((uintptr_t)param1 & 0x1F);
        param1 = param1 + v3;
    }

    v1->unk_00 = (u8)0;
    v1->unk_01 = (u8)0;
    v1->unk_02 = (u8)0;
    v1->unk_03 = 4;
    v1->unk_04 = 0x400131;
    v1->unk_0C = 0;

    v1->unk_34 = param1;
    param1 += WM_SYSTEM_BUF_SIZE;

    v1->unk_38 = param1;
    param1 += v1->unk_2C = ov74_02230A74();

    v1->unk_3C = param1;
    param1 += v1->unk_30 = ov74_02230A7C();

    v1->unk_28 = (WMBssDesc *)param1;
    param1 += sizeof(WMBssDesc);

    v1->unk_24 = (WMScanParam *)param1;
    param1 += sizeof(WMScanParam);

    (void)WM_Init(v1->unk_34, 2);

    v1->unk_10 = ov74_02230A14();
    v1->unk_14 = 0;
    v1->unk_18 = 0;
    v1->unk_1C = 0;
    v1->unk_20 = 0;
    v1->unk_40.unk_00.unk_00.unk_00_0 = 0xF;
    v1->unk_40.unk_00.unk_00.unk_00_8 = 0x1;
    v1->unk_40.unk_00.unk_00.unk_00_12 = 1;
    v1->unk_40.unk_00.unk_04.unk_00_0 = param0->unk_00_0;
    v1->unk_40.unk_00.unk_04.unk_00_8 = param0->unk_00_8;
    v1->unk_40.unk_00.unk_04.unk_00_12 = param0->unk_00_12;
    v1->unk_40.unk_00.unk_04.unk_00_16 = param0->unk_00_16;

    {
        const u16 *v4 = param0->unk_08;
        const u16 *v5 = param0->unk_04;
        u32 v6 = 0;

        while ((v4) && (v6 < 12)) {
            v1->unk_40.unk_08.unk_00.unk_00[v6] = *v4;
            v1->unk_40.unk_08.unk_18.unk_00[v6] = *v5;
            v6++;
            v4++;
            v5++;
        }
    }

    v1->unk_78.unk_00 = *(UnkStruct_ov97_022339EC_sub1 *)&v1->unk_40.unk_00;

    ov74_02231194();

    ov74_02231184()->unk_08 = param1;
    param1 += v1->unk_2C;

    ov74_02231184()->unk_0C = param1;
    param1 += v1->unk_30;

    (void)WM_GetNextTgid();
}

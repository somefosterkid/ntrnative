#include <nitro.h>

typedef struct UnkStruct_ov05_021F5780_1 {
    u8 unk_00[0xC];
    void *unk_0C;
} UnkStruct_ov05_021F5780_1;

typedef struct UnkStruct_ov05_021F5780 {
    u8 unk_00[0x4];
    UnkStruct_ov05_021F5780_1 *unk_04;
} UnkStruct_ov05_021F5780;

u32 ov05_021DC1D0(void *param0);

extern const u32 ov05_021FC6A4[1];

BOOL ov05_021F5780(UnkStruct_ov05_021F5780 *param0)
{
    int i;
    u32 v0 = ov05_021DC1D0(param0->unk_04->unk_0C);

    for (i = 0; i < 1; i++) {
        if (v0 == ov05_021FC6A4[i]) {
            return TRUE;
        }
    }

    return FALSE;
}

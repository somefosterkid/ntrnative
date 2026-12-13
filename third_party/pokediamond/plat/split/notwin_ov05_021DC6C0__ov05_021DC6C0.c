#include <nitro.h>

typedef struct UnkStruct_ov05_021DC6C0_1 {
    u8 unk_00[0x14];
    int unk_14;
    u8 unk_18[0xC];
} UnkStruct_ov05_021DC6C0_1;

typedef struct UnkStruct_ov05_021DC6C0 {
    UnkStruct_ov05_021DC6C0_1 *unk_00;
} UnkStruct_ov05_021DC6C0;

int ov05_021DC6C0(UnkStruct_ov05_021DC6C0 *param0, int param1)
{
    if (param1 >= 23) {
        return 0;
    }

    return param0->unk_00[param1].unk_14;
}

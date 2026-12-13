#include <nitro.h>

typedef struct UnkStruct_ov05_021DFB30_1 {
    u8 unk_00[0x1C];
    u8 unk_1C[0x30];
    u8 unk_4C[0x68];
    int unk_B4;
} UnkStruct_ov05_021DFB30_1;

typedef struct UnkStruct_ov05_021DFB30 {
    u8 unk_00[0xF64];
    u16 unk_F64;
} UnkStruct_ov05_021DFB30;

int ov05_021DD35C(void *param0);
int ov05_021DD474(void *param0, void *param1, int param2);

BOOL ov05_021DFB30(UnkStruct_ov05_021DFB30 *param0, UnkStruct_ov05_021DFB30_1 *param1)
{
    int v0;
    int v1;

    v0 = ov05_021DD35C(param1->unk_00);

    if (param1->unk_B4 > 0) {
        param1->unk_B4--;
    } else {
        v1 = ov05_021DD474(param1->unk_4C, param1->unk_1C, param0->unk_F64);

        if ((v1 == 1) && (v0 == 3)) {
            return 1;
        }
    }

    return 0;
}

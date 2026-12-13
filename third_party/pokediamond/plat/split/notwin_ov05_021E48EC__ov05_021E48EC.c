#include <nitro.h>

typedef struct UnkStruct_ov05_021E48EC {
    int unk_00;
    u8 unk_04[0x14];
    u8 unk_18[192];
} UnkStruct_ov05_021E48EC;

void ov05_021E48EC(void *param0, UnkStruct_ov05_021E48EC *param1)
{
    int v0;
    s32 vcount = GX_GetVCount();

    if (vcount < 192) {
        v0 = param1->unk_00 + param1->unk_18[vcount];

        if (v0 > 255) {
            v0 = 255;
        }

        G2_SetWnd0Position(0, 0, v0, 192);
    }
}

#include <nitro.h>

typedef struct UnkStruct_ov05_021E7944 {
    u8 unk_00[0x4];
    int unk_04;
} UnkStruct_ov05_021E7944;

void ov05_021E78E4(UnkStruct_ov05_021E7944 *param0);

void ov05_021E7944(UnkStruct_ov05_021E7944 *param0)
{
    if (param0->unk_04 == 0) {
        ov05_021E78E4(param0);
    }
}

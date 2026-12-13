#include <nitro.h>

typedef struct UnkStruct_ov05_021E7924 {
    u8 unk_00[0x4];
    int unk_04;
} UnkStruct_ov05_021E7924;

void ov05_021E7864(UnkStruct_ov05_021E7924 *param0);

void ov05_021E7924(UnkStruct_ov05_021E7924 *param0)
{
    if (param0->unk_04 == 0) {
        ov05_021E7864(param0);
    }
}

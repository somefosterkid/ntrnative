/* ov05_021DCE00: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite_resource.h"
#include "sprite_transfer.h"

#include "../notwin/ov05_021DCBFC.h"

SpriteResource *ov05_021DC7B0(s32, s32, s32, s32, s32, s32);

void ov05_021DCE00(UnkStruct_ov05_021DCE00 *arg0, s32 arg1, SpriteResource **arg2) {
    SpriteResource *temp_r0;

    if (arg1 != -1) {
        temp_r0 = ov05_021DC7B0(arg0->unk_18, 0, arg1, arg0->unk_08, arg0->unk_108, 1);
        *arg2 = temp_r0;
        SpriteTransfer_RequestCharAtEnd(temp_r0);
        SpriteResource_ReleaseData(*arg2);
    }
}

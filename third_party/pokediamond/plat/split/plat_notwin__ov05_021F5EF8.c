/* FishingTask_ReelFishIn: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021F5ED4.h"

s32 PrintFishingMessage(void *, s32);

s32 FishingTask_ReelFishIn(UnkStruct_ov05_021F5EF8 *arg0) {
    s32 temp_r1;

    temp_r1 = arg0->unk_10 + 1;
    arg0->unk_10 = temp_r1;
    if (temp_r1 > 0xF) {
        arg0->unk_10 = 0;
        arg0->unk_0C = 8;
        PrintFishingMessage(arg0, 0x39);
    }
    return 0;
}

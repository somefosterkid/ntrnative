/* WifiBattleTower_ScreenExit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222DFD4.h"

s32 WifiBattleTower_FreeBgLayers(s32);
s32 ov82_0222E474(void *);
s32 ov82_0222E504(void);

s32 WifiBattleTower_ScreenExit(UnkStruct_ov82_0222E138 *arg0) {
    s32 temp_r0;

    ov82_0222E504();
    ov82_0222E474(arg0);
    WifiBattleTower_FreeBgLayers(arg0->unk_04);
    temp_r0 = arg0->unk_14;
    arg0->unk_10 = temp_r0;
    if (temp_r0 == 0) {
        return 5;
    }
    return 1;
}

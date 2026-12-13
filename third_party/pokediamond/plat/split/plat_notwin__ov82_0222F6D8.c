/* WifiBattleTower_SetSelectionArrowsVisible: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov82_0222F6D8.h"

void WifiBattleTower_SetSelectionArrowsVisible(UnkStruct_ov82_0222F6D8 *arg0, u32 arg1, s32 arg2) {
    if (arg1 <= 1U) {
        Sprite_SetDrawFlag(arg0->unk_D78, arg2);
        Sprite_SetDrawFlag(arg0->unk_D7C, arg2);
    }
}

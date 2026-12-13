/* ov84_021D88A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov84_021D87B0.h"

s32 ov84_021D8958(void);

s32 ov84_021D88A4(UnkStruct_ov84_021D88A4 *arg0) {
    if (ov84_021D8958() != 0) {
        Sprite_SetAnim(arg0->unk_08, 1U);
        Sprite_SetDrawFlag(arg0->unk_08, 1);
        return 1;
    }
    return 0;
}

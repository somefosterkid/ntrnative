/* ov84_021D9C80: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"

#include "../notwin/ov84_021D93C8.h"

s32 ov84_021DA078(void);

s32 ov84_021D9C80(UnkStruct_ov84_021D9C80 *arg0) {
    if (ov84_021DA078() != 0) {
        Sprite_SetAnim(arg0->unk_10, 2U);
        Sprite_SetDrawFlag(arg0->unk_10, 1);
        return 1;
    }
    return 0;
}

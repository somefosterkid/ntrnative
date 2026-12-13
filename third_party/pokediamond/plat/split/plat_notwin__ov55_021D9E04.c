/* ov55_021D9E04: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "screen_fade.h"

#include "../notwin/ov55_021D95EC.h"

s32 ov55_021D9E04(UnkStruct_ov55_021D9E04 *arg0, s32 arg1) {
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, 0U, 6, 1, HEAP_ID_52);
    arg0->unk_3B0 = 0x18;
    return arg1;
}

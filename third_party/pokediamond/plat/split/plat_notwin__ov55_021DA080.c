/* ov55_021DA080: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "screen_fade.h"

s32 ov55_021DA080(void) {
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, 0U, 6, 1, HEAP_ID_52);
    return 2;
}

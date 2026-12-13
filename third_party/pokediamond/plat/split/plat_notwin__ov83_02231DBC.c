/* DoScreenTransitionToState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/fade_types.h"
#include "screen_fade.h"

#include "../notwin/ov83_02231AA0.h"

void DoScreenTransitionToState(UnkStruct_ov83_02231DBC *arg0, enum FadeType arg1, s32 arg2, s32 *arg3) {
    StartScreenFade(FADE_BOTH_SCREENS, arg1, arg1, 0U, 6, 1, 0x57);
    if (arg3 != NULL) {
        *arg3 = 0x1B;
    }
    arg0->unk_2BE0 = arg2;
}

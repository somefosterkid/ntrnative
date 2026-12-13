/* TradeSendPhase_IsBrightnessAnimDone: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov81_022393A4.h"

s32 TradeSendPhase_IsBrightnessAnimDone(UnkStruct_ov81_0223950C *arg0) {
    if (arg0->unk_64 == 0) {
        return 1;
    }
    return 0;
}

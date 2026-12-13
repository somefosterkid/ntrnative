/* TradeReceivePhase_IsBrightnessAnimDone: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov81_0223CCA8.h"

s32 TradeReceivePhase_IsBrightnessAnimDone(UnkStruct_ov81_0223CCF8 *arg0) {
    if (arg0->unk_68 == 0) {
        return 1;
    }
    return 0;
}

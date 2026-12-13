/* TradeSequence_GetReceivingSpecies: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/gx/g2.h"

#include "../notwin/ov84_021D82B8.h"

void TradeSequence_GetReceivingSpecies(UnkStruct_ov84_021D847C *arg0, struct DpEndCreditsApp *arg1) {
    arg0->unk_04 = 0;
    arg0->unk_00 = arg1;
    arg0->unk_08 = 0;
    arg0->unk_0C = 0x400;
    G2x_SetBlendAlpha_(0x04001050U, 2, 0x3F, 0, 0x10);
}

/* GTSNetworkHandler_ExchangeFinishRequest: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/networking.h"

#include "../notwin/ov80_02234BF4.h"

s32 GTSNetworkHandler_ExchangeFinishRequest(UnkStruct_ov80_02234DF8 *arg0) {
    GTSNetworking_ExchangeFinish();
    arg0->unk_2C = 0xF;
    return 3;
}

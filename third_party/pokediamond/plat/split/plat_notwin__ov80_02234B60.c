/* GTSNetworkHandler_FinishPost: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/networking.h"

#include "../notwin/ov80_022348CC.h"

s32 GTSNetworkHandler_FinishPost(UnkStruct_ov80_02234B60 *arg0) {
    GTSNetworking_PostFinish();
    arg0->unk_2C = 5;
    arg0->unk_36 = 1;
    return 3;
}

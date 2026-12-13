/* GTSNetworkHandler_CleanupStrings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022348CC.h"

s32 String_Delete(s32);

void GTSNetworkHandler_CleanupStrings(UnkStruct_ov80_022349BC *arg0) {
    String_Delete(arg0->unk_B4C);
}

/* ov80_022369F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/networking.h"

#include "../notwin/ov80_022369F0.h"

s32 ov80_022369F0(UnkStruct_ov80_022369F0 *arg0) {
    GTSNetworking_InitConnection();
    arg0->unk_2C = 8;
    return 3;
}

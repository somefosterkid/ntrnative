/* GTSWFCInit_CleanupStrings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_gf.h"

#include "../notwin/ov80_02236488.h"

void GTSWFCInit_CleanupStrings(UnkStruct_ov80_0223669C *arg0) {
    String_Free(arg0->unk_B50);
    String_Free(arg0->unk_B7C);
    String_Free(arg0->unk_B4C);
}

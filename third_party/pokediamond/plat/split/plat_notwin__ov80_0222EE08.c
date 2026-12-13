/* GTSMainMenu_CleanupStrings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_gf.h"

#include "../notwin/ov80_0222EB40.h"

void GTSMainMenu_CleanupStrings(UnkStruct_ov80_0222EE08 *arg0) {
    String_Free(arg0->unk_B4C);
    String_Free(arg0->unk_B50);
}

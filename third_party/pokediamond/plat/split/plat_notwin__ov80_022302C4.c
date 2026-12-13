/* GTSSearchListing_FreeStrings: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_gf.h"

#include "../notwin/ov80_022300CC.h"

void GTSSearchListing_FreeStrings(UnkStruct_ov80_022302C4 *arg0) {
    String_Free(arg0->unk_B54);
    String_Free(arg0->unk_B58);
    String_Free(arg0->unk_B4C);
}

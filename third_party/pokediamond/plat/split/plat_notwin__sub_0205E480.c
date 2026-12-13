/* sub_0205E480: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0205E480.h"

s32 TryReplaceLowestChainRecord(void *, s32);
s32 IncWithCap(s32);

void sub_0205E480(UnkStruct_sub_0205E480 *arg0) {
    IncWithCap(arg0->unk_90 + 4);
    TryReplaceLowestChainRecord(arg0, arg0->unk_90);
}

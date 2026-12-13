/* GetAnimStartFrame: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0201FBEC.h"

s32 *Billboard_GetAnimAt(s32);

s32 GetAnimStartFrame(UnkStruct_sub_0201FBEC *arg0) {
    return *Billboard_GetAnimAt(arg0->unk_20) << 0xC;
}

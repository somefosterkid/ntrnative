/* GTSSearch_GetRequirementsCursorIndex: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02230FF0.h"

s32 GTSSearch_GetRequirementsCursorIndex(UnkStruct_ov80_02230FF0 *arg0) {
    UnkStruct_ov80_02230FF0_1 *temp_r1;

    temp_r1 = arg0->unk_FE0;
    if (temp_r1->unk_24 == 0) {
        return temp_r1->unk_28;
    }
    return temp_r1->unk_2C + 3;
}

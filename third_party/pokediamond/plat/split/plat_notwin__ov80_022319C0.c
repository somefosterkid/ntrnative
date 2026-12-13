/* GTSSearch_RequirementsMatch: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02231828.h"

s32 GTSSearch_RequirementsMatch(UnkStruct_ov80_022319C0 *arg0, UnkStruct_ov80_022319C0_1 *arg1) {
    if ((arg0->unk_00 == arg1->unk_00) && (arg0->unk_02 == arg1->unk_02) && (arg0->unk_03 == arg1->unk_03) && (arg0->unk_04 == arg1->unk_04)) {
        return 1;
    }
    return 0;
}

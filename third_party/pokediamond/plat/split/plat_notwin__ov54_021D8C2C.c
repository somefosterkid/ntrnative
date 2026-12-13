/* ov54_021D8C2C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "trainer_info.h"

#include "../notwin/ov54_021D8C2C.h"

BOOL ov54_021D8C2C(UnkStruct_ov54_021D8C2C *arg0)
{
    int i;
    BOOL changed = 0;

    for (i = 0; i < 5; i++) {
        arg0->unk_364[i].unk_04 = arg0->unk_364[i].unk_00;
        arg0->unk_364[i].unk_00 = CommInfo_TrainerInfo(i);
    }

    for (i = 0; i < 5; i++) {
        if (arg0->unk_364[i].unk_04 != arg0->unk_364[i].unk_00) {
            changed = 1;
            if (arg0->unk_364[i].unk_00 == NULL) {
                arg0->unk_38C[i] = 3;
            } else {
                arg0->unk_38C[i] = 1;
            }
        }
    }
    return changed;
}

/* ov56_02212F28: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/wi_fi_list.h"

#include "../notwin/ov56_02212E0C.h"

int ov56_02212F28(UnkStruct_ov56_02212F28 *arg0) {
    int i;
    int count = 0;

    for (i = 0; i < 0x20; i++) {
        if (arg0->unk_2C[i] != arg0->unk_04[i + 1].unk_1B) {
            arg0->unk_2C[i] = arg0->unk_04[i + 1].unk_1B;
            sub_020282E8(arg0->unk_00, i, 7, arg0->unk_04[i + 1].unk_1D);
            sub_020282E8(arg0->unk_00, i, 8, arg0->unk_04[i + 1].unk_1E);
            count++;
        }
    }
    return count;
}

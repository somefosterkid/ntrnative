/* ov56_02212EFC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nintendo_wfc/main.h"

#include "../notwin/ov56_02212E0C.h"

int ov56_02212EFC(UnkStruct_ov56_02212EFC *arg0) {
    int i;
    int count = 0;

    for (i = 0; i < 0x20; i++) {
        arg0->unk_0C[i] = 0;
        if (NintendoWFC_GetFriendStatus(i) != 0) {
            arg0->unk_0C[count] = i + 1;
            count++;
        }
    }
    return count;
}

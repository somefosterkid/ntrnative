/* ov56_02213938: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"
#include "string_list.h"

#include "../notwin/ov56_02213938.h"

int ov56_02213938(UnkStruct_ov56_02213938 *arg0) {
    int count = 0;
    int i;

    for (i = 0; i < 0x20; i++) {
        if (arg0->unk_0C[i] != 0) {
            StringList_AddFromString(arg0->unk_B0, arg0->unk_174, arg0->unk_0C[i] - 1);
            count++;
        }
    }
    StringList_AddFromMessageBank(arg0->unk_B0, arg0->unk_CC, 0x1B, 0x20);
    StringList_AddFromMessageBank(arg0->unk_B0, arg0->unk_CC, 0x2E, -2);
    return count;
}

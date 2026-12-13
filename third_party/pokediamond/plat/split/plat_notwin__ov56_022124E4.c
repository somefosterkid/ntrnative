/* ov56_022124E4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_gf.h"

#include "../notwin/ov56_022122D4.h"

void ov56_022124E4(UnkStruct_ov56_022124E4 *arg0) {
    int i;

    for (i = 0; i < 0x20; i++) {
        String_Free(arg0->unk_D4[i]);
    }
    String_Free(arg0->unk_160);
    String_Free(arg0->unk_15C);
    String_Free(arg0->unk_174);
    for (i = 0; i < 4; i++) {
        String_Free(arg0->unk_164[i]);
    }
    String_Free(arg0->unk_158);
}

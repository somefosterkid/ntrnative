/* ov17_021D9BCC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_template.h"

#include "../notwin/ov17_021D9BCC.h"

s32 ov17_021D9B30(void);

void ov17_021D9BCC(UnkStruct_ov17_021D9BCC *arg0) {
    ov17_021D9B30();
    StringTemplate_Free(arg0->unk_6D4);
    arg0->unk_6D4 = NULL;
}

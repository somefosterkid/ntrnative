/* ov63_021D9F00: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov63_021D93F0.h"

void ov63_021D9F00(UnkStruct_ov63_021D9F00 *arg0) {
    s32 temp_r1;

    temp_r1 = arg0->unk_08;
    arg0->unk_08 = (s32) (temp_r1 + 1);
    if (temp_r1 > 3) {
        Bg_SetOffset(arg0->unk_0C, 2U, 1U, 1);
        arg0->unk_08 = 0;
    }
}

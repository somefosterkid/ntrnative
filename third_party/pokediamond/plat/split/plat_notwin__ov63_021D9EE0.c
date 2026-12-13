/* ov63_021D9EE0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov63_021D93F0.h"

void ov63_021D9EE0(UnkStruct_ov63_021D9EE0 *arg0) {
    s32 temp_r1;

    temp_r1 = arg0->unk_08;
    arg0->unk_08 = (s32) (temp_r1 + 1);
    if (temp_r1 > 0x18) {
        Bg_SetOffset(arg0->unk_0C, 1U, 4U, -1);
        arg0->unk_08 = 0;
    }
}

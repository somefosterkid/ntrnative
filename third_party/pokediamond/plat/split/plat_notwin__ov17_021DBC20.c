/* ov17_021DBC20: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay022/ov22_02254DE0.h"

#include "../notwin/ov17_021DBC20.h"

void ov17_021DB960(void *param0, int *param1, int *param2);

void ov17_021DBC20(UnkStruct_ov22_02259560 *param0, int *param1, int *param2)
{
    if (param0->unk_04 < 3) {
        ov22_02254F84(param0->unk_00, param1, param2);
        return;
    }
    ov17_021DB960(param0->unk_00, param1, param2);
}

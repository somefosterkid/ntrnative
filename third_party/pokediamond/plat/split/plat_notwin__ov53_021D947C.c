/* ov53_021D947C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "overlay058/struct_ov58_021D2820.h"
#include "touch_pad.h"

#include "overlay058/struct_ov58_021D2820.h"
#include "touch_pad.h"

void ov53_021D947C(UnkStruct_ov58_021D2820 *param0, TouchPadDataBuffer *param1, int param2, int param3)
{
    int v0;

    if (param1->bufferSize != 0) {
        param0->unk_00[0] = param1->buffer[0].x;
        param0->unk_04[0] = param1->buffer[0].y;

        v0 = param1->bufferSize - 1;

        param0->unk_00[1] = param1->buffer[v0].x;
        param0->unk_04[1] = param1->buffer[v0].y;
    }

    if (param1->bufferSize >= 2) {
        param0->unk_08_3 = 2;
    } else {
        param0->unk_08_3 = param1->bufferSize;
    }

    param0->unk_08_0 = param2;
    param0->unk_08_6 = param3;
}

/* sub_0200FDC4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/graphics.h"
#include "hardware_window.h"
#include "heap.h"
#include "inlines.h"
#include "screen_fade.h"

#include "../notwin/sub_0200FDC4.h"

BOOL sub_0200FE90(UnkStruct_02010EA4 *param0);
void sub_0200F62C(int param0, HardwareWindowSettings *param1, enum DSScreen screen);

BOOL sub_0200FDC4(ScreenFade *param0)
{
    UnkStruct_02010EA4 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02010EA4 *)param0->data;

    switch (param0->state) {
    case 1:
        v1 = sub_0200FE90(&v0[0]);
        v1 += sub_0200FE90(&v0[1]);

        if (v1 == 2) {
            sub_0200F62C(v0[0].unk_44, param0->hwSettings, param0->screen);
            param0->state++;
        }
        break;
    case 2:
        Heap_Free(param0->data);
        param0->data = NULL;
        param0->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        break;
    }

    return v2;
}

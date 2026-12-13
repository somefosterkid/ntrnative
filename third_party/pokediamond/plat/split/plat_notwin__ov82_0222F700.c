/* ov82_0222F700: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_window.h"

#include "../notwin/ov82_0222F700.h"

void ov82_0222F700(UnkStruct_ov82_0222F700 *arg0) {
    if (arg0->unk_EB4 == NULL) {
        arg0->unk_EB4 = Window_AddWaitDial(&arg0->unk_D80, 1U);
    }
}

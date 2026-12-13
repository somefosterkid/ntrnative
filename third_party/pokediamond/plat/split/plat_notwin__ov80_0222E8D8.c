/* ov80_0222E8D8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "render_window.h"

#include "../notwin/ov80_0222E868.h"

void ov80_0222E8D8(UnkStruct_ov80_0222E8D8 *arg0) {
    void *temp_r0;

    temp_r0 = arg0->unk_FD8;
    if (temp_r0 != NULL) {
        DestroyWaitDial(temp_r0);
        arg0->unk_FD8 = NULL;
    }
}

/* ov82_0222F724: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "render_window.h"

#include "../notwin/ov82_0222F6D8.h"

void ov82_0222F724(UnkStruct_ov82_0222F724 *arg0) {
    void *temp_r0;

    temp_r0 = arg0->unk_EB4;
    if (temp_r0 != NULL) {
        DestroyWaitDial(temp_r0);
        arg0->unk_EB4 = NULL;
    }
}

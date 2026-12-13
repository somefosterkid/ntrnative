/* ov16_021D9F8C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/ov16_021D9F8C.h"

void ov16_021D9F8C(UnkStruct_ov16_021D9F8C *arg0) {
    if (gSystem.touchHeld != 0) {
        arg0->unk_1758 = 0;
        return;
    }
    if (gSystem.heldKeys != 0) {
        arg0->unk_1758 = 1;
    }
}

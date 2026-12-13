/* ov05_021E5E74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"

void ov05_021E5E74(s32 arg0) {
    Easy3DModel_Release(arg0 + 4);
    Easy3DAnim_Release(arg0 + 0x14, arg0 + 0x28);
}

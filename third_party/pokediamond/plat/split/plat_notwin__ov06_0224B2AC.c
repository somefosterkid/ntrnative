/* ov06_0224B2AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"

void ov06_0224B2AC(s32 arg0) {
    Easy3DModel_Release(arg0 + 4);
    Easy3DAnim_Release(arg0 + 0x14, arg0 + 0x28);
}

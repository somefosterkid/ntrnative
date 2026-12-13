/* ov05_021E5B18: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"

#include "../notwin/ov05_021E5AE0.h"

void ov05_021E5B18(UnkStruct_ov05_021E5AE0 *arg0) {
    Easy3DModel_Release(&arg0->unk_04);
    Easy3DAnim_Release(&arg0->unk_14, &arg0->unk_28);
}

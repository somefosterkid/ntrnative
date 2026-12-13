/* ov05_021E5CF4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d_object.h"

#include "../notwin/ov05_021E5C8C.h"

void ov05_021E5CF4(UnkStruct_ov05_021E5C8C *arg0) {
    Easy3DModel_Release(&arg0->unk_08);
    Easy3DAnim_Release(&arg0->unk_18, &arg0->unk_2C);
}

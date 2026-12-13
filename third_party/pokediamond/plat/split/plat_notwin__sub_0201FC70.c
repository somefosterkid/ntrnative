/* ReleaseVRAMKeysAndModelSet: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/kernel.h"

#include "../notwin/sub_0201FC54.h"

s32 ReleaseVRAMKeys(s32, s32 *, s32 *, s32 *);

void ReleaseVRAMKeysAndModelSet(UnkStruct_sub_0201FC70 *arg0) {
    s32 sp8;
    s32 sp4;
    s32 sp0;

    NNS_G3dReleaseMdlSet(arg0->unk_78);
    ReleaseVRAMKeys(arg0->unk_80, &sp4, &sp8, &sp0);
}

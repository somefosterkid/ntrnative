/* ov06_022494E4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/model.h"
#include "nnsys/g3d/model_inline.h"

#include "../notwin/ov06_02249388.h"

void ov06_022494E4(UnkStruct_ov06_022494E4 *arg0, s32 arg1) {
    NNSi_G3dModifyPolygonAttrMask(arg0->unk_124, 1, 0x1F0000U);
    NNS_G3dMdlSetMdlAlphaAll(arg0->unk_124, arg1);
}

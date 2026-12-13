/* ov05_021E51EC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld2), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/kernel.h"
#include "overlay005/field_effect_manager.h"

void ov05_021E5198(FieldEffectManager *, NNSG3dRenderObj *, NNSG3dResMdl **, NNSG3dResFileHeader **);

void ov05_021E51EC(FieldEffectManager *arg0, u32 arg1, s32 arg2, NNSG3dRenderObj *arg3, NNSG3dResMdl **arg4, NNSG3dResFileHeader **arg5) {
    *arg5 = FieldEffectManager_AllocAndReadNARCWholeMember(arg0, arg1, arg2);
    ov05_021E5198(arg0, arg3, arg4, arg5);
}

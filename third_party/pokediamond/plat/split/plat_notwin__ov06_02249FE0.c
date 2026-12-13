/* ov06_02249FE0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/kernel.h"
#include "nnsys/g3d/model_inline.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov06_02249FE0.h"

void NNS_G3dMdlSetMdlAlphaAll(NNSG3dResMdl *pMdl, int alpha);

void ov06_02249FE0(OverworldAnimManager *arg0, void *arg1_)
{
    UnkStruct_ov06_02249FE0 *arg1 = arg1_;
        if (arg1->unk_08 != 1) {
        VecFx32 pos;
        VecFx32 scale = { 0x1000, 0x1000, 0x1000 };
        MtxFx33 rot = { 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000 };

        OverworldAnimManager_GetPosition(arg0, &pos);
        NNSi_G3dModifyPolygonAttrMask(arg1->unk_18, 1, 0x1F0000);
        NNS_G3dMdlSetMdlAlphaAll(arg1->unk_18, arg1->unk_0C);
        Easy3D_DrawRenderObj(arg1->unk_14, &pos, &rot, &scale);
    }
}

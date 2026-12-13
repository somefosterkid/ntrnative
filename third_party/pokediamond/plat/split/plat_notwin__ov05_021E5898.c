/* ov05_021E5898: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "fx_util.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/fx/fx_mtx33.h"
#include "nitro/mi/memory.h"
#include "nnsys/g3d/glbstate.h"
#include "nnsys/g3d/kernel.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov05_021E5898.h"

void ov05_021E5898(OverworldAnimManager *animMan, UnkStruct_ov05_021E5898 *param1)
{
    VecFx32 pos;
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    MtxFx33 rot = { FX32_ONE, 0, 0, 0, FX32_ONE, 0, 0, 0, FX32_ONE };
    MtxFx33 invView;
    MtxFx43 *invV;

    OverworldAnimManager_GetPosition(animMan, &pos);

    pos.y += 25 * FX32_ONE;
    pos.z -= 5 * FX32_ONE;

    invV = NNS_G3dGlbGetInvV();
    MTX_Rot33Angles(&rot, 90, 0, 0);
    MI_Copy36B(invV, &invView);
    MTX_Concat33(&rot, &invView, &rot);

    Easy3D_DrawRenderObjSimple(&param1->model->renderObj, &pos, &rot, &scale);
}

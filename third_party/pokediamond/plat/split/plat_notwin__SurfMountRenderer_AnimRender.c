/* SurfMountRenderer_AnimRender: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "fx_util.h"
#include "nitro/fs/file.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/kernel.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov06_0224AD44.h"

extern const VecFx32 ov06_02251BE8;
extern const MtxFx33 ov06_02251C08;
void OverworldAnimManager_GetPosition(OverworldAnimManager *manager, VecFx32 *position);
void Easy3D_DrawRenderObj(NNSG3dRenderObj *renderObj, const VecFx32 *pos, const MtxFx33 *rot, const VecFx32 *scale);

void SurfMountRenderer_AnimRender(OverworldAnimManager *manager, UnkStruct_SurfMountRenderer *renderer)
{
    VecFx32 pos;
    VecFx32 scale;
    MtxFx33 rot;

    if (renderer->inactive == 1 || renderer->dir == -1) {
        return;
    }

    renderer->counter++;
    scale = ov06_02251BE8;
    rot = ov06_02251C08;

    switch (renderer->dir) {
    case 0:
        MTX_Rot33Angles(&rot, 0, 180, 0);
        break;
    case 1:
        MTX_Rot33Angles(&rot, 0, 0, 0);
        break;
    case 2:
        MTX_Rot33Angles(&rot, 0, 270, 0);
        break;
    case 3:
        MTX_Rot33Angles(&rot, 0, 90, 0);
        break;
    }

    OverworldAnimManager_GetPosition(manager, &pos);
    Easy3D_DrawRenderObj(&renderer->resources->renderObj, &pos, &rot, &scale);
}

/* ov06_02249700: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/kernel.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov06_02249700.h"

extern const VecFx32 ov06_0225187C;
extern const MtxFx33 ov06_022518E8;
void OverworldAnimManager_GetPosition(OverworldAnimManager *manager, VecFx32 *position);
void Easy3D_DrawRenderObj(NNSG3dRenderObj *renderObj, const VecFx32 *pos, const MtxFx33 *rot, const VecFx32 *scale);

void ov06_02249700(OverworldAnimManager *manager, UnkStruct_ov06_02249700 *arg1)
{
    VecFx32 pos;
    VecFx32 scale;
    MtxFx33 rot;

    if (arg1->unk_0C == 1) {
        return;
    }

    scale = ov06_0225187C;
    rot = ov06_022518E8;
    OverworldAnimManager_GetPosition(manager, &pos);
    pos.x -= 0x800;
    pos.y -= 0x4000;
    pos.z += 0x1000;

    switch (arg1->unk_10) {
    case 0:
        Easy3D_DrawRenderObj(&arg1->unk_18->renderObjs[0], &pos, &rot, &scale);
        break;
    case 1:
        Easy3D_DrawRenderObj(&arg1->unk_18->renderObjs[1], &pos, &rot, &scale);
        break;
    case 2:
        Easy3D_DrawRenderObj(&arg1->unk_18->renderObjs[2], &pos, &rot, &scale);
        break;
    }
}

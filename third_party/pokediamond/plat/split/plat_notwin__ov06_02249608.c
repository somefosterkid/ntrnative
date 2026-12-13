/* ov06_02249608: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/kernel.h"
#include "overworld_anim_manager.h"

#include "../notwin/ov06_02249608.h"

void ov06_0224931C(UnkStruct_ov06_02249608_1 *arg0, VecFx32 *arg1);

void ov06_02249608(OverworldAnimManager *arg0, void *arg1_)
{
    UnkStruct_ov06_02249608 *arg1 = arg1_;
        if (arg1->unk_0C != 1) {
        VecFx32 pos;
        VecFx32 scale;
        MtxFx33 rot = { 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000 };

        ov06_0224931C(arg1->unk_18, &scale);
        OverworldAnimManager_GetPosition(arg0, &pos);
        pos.x -= 0x800;
        pos.y -= 0x4000;
        pos.z += 0x1000;
        Easy3D_DrawRenderObj(&arg1->unk_18->unk_28, &pos, &rot, &scale);
    }
}

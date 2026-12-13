/* BerryPatchMoistureEffect_Render: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "easy3d.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/kernel.h"
#include "overworld_anim_manager.h"
#include "simple3d.h"

#include "../notwin/ov06_0224A384.h"

void BerryPatchMoistureEffect_Render(OverworldAnimManager *arg0, void *arg1_)
{
    UnkStruct_BPME *arg1 = arg1_;
        if (arg1->unk_08 != 1) {
        VecFx32 pos;
        VecFx32 scale = { 0x1000, 0x1000, 0x1000 };
        MtxFx33 rot = { 0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000 };

        OverworldAnimManager_GetPosition(arg0, &pos);
        Easy3D_DrawRenderObj((NNSG3dRenderObj *)&arg1->unk_14->unk_04[arg1->unk_0C], &pos, &rot, &scale);
    }
}

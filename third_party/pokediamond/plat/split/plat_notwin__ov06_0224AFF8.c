/* ov06_0224AFF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_0224AFF8.h"
#include "easy3d.h"
#include "fx_util.h"
#include "nitro/fx/fx.h"
#include "overworld_anim_manager.h"

extern const VecFx32 ov06_02251C2C;
extern const MtxFx33 ov06_02251C4C;
#include "notwin/ov06_0224AFF8.h"

void ov06_0224AFF8(OverworldAnimManager *animMan, void *context)
{
    DPDirectionalAnimContext *ctx = context;
    VecFx32 pos;
    VecFx32 scale;
    MtxFx33 rot;

    if (ctx->inactive != TRUE && ctx->resources->modelReady != 0) {
        ctx->counter++;
        scale = ov06_02251C2C;
        rot = ov06_02251C4C;

        switch (ctx->direction) {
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

        OverworldAnimManager_GetPosition(animMan, &pos);
        Easy3D_DrawRenderObj(&ctx->resources->renderObj, &pos, &rot, &scale);
    }
}

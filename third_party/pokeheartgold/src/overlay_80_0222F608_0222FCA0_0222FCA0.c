#include "global.h"

#include "frontier/frontier_script_manager.h"

#include "frontier/frontier.h"
#include "frontier/overlay_80_0222BDF4.h"
#include "overlay_80_battle_factory.h"

s32 ov80_0222FCA0(FrontierScriptContext *arg0);

s32 ov80_0222FCA0(FrontierScriptContext *ctx) {
    BattleFactory *v0;

    ov80_0222BE9C(ctx, ctx->data[0]);
    v0 = Frontier_GetData(ctx->frontierSystem->frontier);
    if ((u32)v0->msgsReceived >= 2U) {
        v0->msgsReceived = 0U;
        return 1;
    }
    return 0;
}

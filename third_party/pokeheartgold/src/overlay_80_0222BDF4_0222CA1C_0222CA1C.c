#include "global.h"

#include "frontier/frontier_script_manager.h"

#include "frontier/overlay_80_0222BDF4.h"

#include "sprite_system.h"
#include "frontier_graphics.h"
#include "frontier_launch.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
ManagedSprite *ov80_02239700(FrontierGraphics *, u16);
#else
ManagedSprite *ov80_02239700(FrontierGraphics *, u32);
#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov80_02239708(FrontierGraphics *, u16, int);
#else
void ov80_02239708(FrontierGraphics *, u32, int);
#endif

s32 FrtCmd_049(FrontierScriptContext *arg0);

s32 FrtCmd_049(FrontierScriptContext *ctx) {
    FrontierGraphics *v0;
    u32 v1;
    u32 seqno;

    v1 = FrontierScript_ReadVar(ctx);
    seqno = FrontierScript_ReadVar(ctx);
    v0 = sub_0209680C(ctx->frontierSystem->frontier);
    ManagedSprite_SetAnim(ov80_02239700(v0, v1), (s32)seqno);
    ov80_02239708(v0, v1, 1);
    return 0;
}

s32 FrtCmd_050(FrontierScriptContext *arg0);

s32 FrtCmd_050(FrontierScriptContext *ctx) {
    u32 v0;

    v0 = FrontierScript_ReadVar(ctx);
    ov80_02239708(sub_0209680C(ctx->frontierSystem->frontier), v0, 0);
    return 0;
}

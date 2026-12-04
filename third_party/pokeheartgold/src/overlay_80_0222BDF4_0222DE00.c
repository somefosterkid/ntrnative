#include "global.h"
#include "frontier_graphics.h"

#include "frontier_launch.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "sys_task_api.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierParticleSystem;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct G3DPipelineBuffers;
struct Menu;
struct MsgData;
struct MessageFormat;
struct UnkStruct_ov63_0222BCE8_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222D1C0_t;
struct UnkStruct_ov42_022299C0;
struct UnkStruct_ov63_0222D848_t;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;
typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct FrontierParticleSystem FrontierParticleSystem;
BOOL ov80_02239A74(FrontierParticleSystem *fps);
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
void ov80_0222F4F0(SysTask *param0, void *param1);

BOOL ov80_0222DE00(FrontierScriptContext *ctx);
BOOL FrtCmd_076(FrontierScriptContext *ctx);

BOOL ov80_0222DE9C(FrontierScriptContext *ctx);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
BOOL FrtCmd_077(FrontierScriptContext *usageContext);

BOOL ov80_0222DE00(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    FrontierGraphics *graphics = sub_0209680C(scriptMan->frontier);

    return ov80_02239A74(graphics->particleSys) == 1;
}

BOOL FrtCmd_076(FrontierScriptContext *ctx) {
    FrontierScriptManager *v0 = ctx->frontierSystem;
    FrontierGraphics *v1 = sub_0209680C(v0->frontier);
    u16 v2, v3, v4, v5;
    UnkStruct_ov104_0223319C *v6 = &v1->unk_A4;

    if (v6->unk_00 != 0L) {
        ((0) ? (void)0 : GF_AssertFail());
        SysTask_Destroy(v6->unk_00);
    }

    v2 = FrontierScript_ReadVar(ctx);
    v3 = FrontierScript_ReadVar(ctx);
    v4 = FrontierScript_ReadVar(ctx);
    v5 = FrontierScript_ReadVar(ctx);

    MI_CpuClear8(v6, sizeof(UnkStruct_ov104_0223319C));

    v6->unk_04 = v2;
    v6->unk_06 = v3;
    v6->unk_09 = v4;
    v6->unk_0A = v5;
    v6->unk_00 = SysTask_CreateOnMainQueue(ov80_0222F4F0, v6, 70000);

    return 0;
}

BOOL FrtCmd_077(FrontierScriptContext *usageContext) {
    FrontierScriptContext_Pause(usageContext, ov80_0222DE9C);
    return 1;
}

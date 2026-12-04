#include "global.h"

#include "frontier_launch.h"

#include "constants/heap.h"

#include "library/spl_emitter.h"
#include "library/spl_manager.h"

#include "bg_window.h"
#include "camera.h"
#include "overlay_42.h"
#include "palette.h"
#include "pm_string.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "particle_system.h"
#include "frontier_graphics.h"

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

u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);

typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;


typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;

typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;

typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;




SPLEmitter *sub_02015494(ParticleSystem *particleSystem, int resourceID, SPLEmitterCallback callback, void *param);

typedef struct FrontierParticleSystem FrontierParticleSystem;

ParticleSystem *ov80_02239A60(FrontierParticleSystem *fps, int index);

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

BOOL FrtCmd_067(FrontierScriptContext *ctx);

BOOL ov80_0222DE00(FrontierScriptContext *ctx);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
BOOL FrtCmd_068(FrontierScriptContext *usageContext);

BOOL FrtCmd_067(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    FrontierGraphics *graphics = sub_0209680C(scriptMan->frontier);
    u16 index = FrontierScript_ReadVar(ctx);
    u16 resourceID = FrontierScript_ReadVar(ctx);
    ParticleSystem *particleSystem = ov80_02239A60(graphics->particleSys, index);

    sub_02015494(particleSystem, resourceID, NULL, NULL);

    return FALSE;
}

BOOL FrtCmd_068(FrontierScriptContext *usageContext) {
    FrontierScriptContext_Pause(usageContext, ov80_0222DE00);
    return 1;
}

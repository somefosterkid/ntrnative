#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;

struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct Menu;

struct MsgData;

struct MessageFormat;

typedef struct BattleFrontier BattleFrontier;

typedef struct Menu Menu;

u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);

void FrontierScriptContext_Stop(FrontierScriptContext *ctx);

#if defined(SDK_PORT) || defined(NONMATCHING)
void sub_02096854(BattleFrontier *frontier, s8 sceneID, s16 entryPointOffset);
#else
void sub_02096854(BattleFrontier *frontier, u16 sceneID, u16 entryPointOffset);
#endif

BOOL FrtCmd_004(FrontierScriptContext *ctx);

u16 *ov80_0222BE24(FrontierScriptContext *ctx, u16 varID);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
BOOL ov80_0222BF5C(FrontierScriptContext *ctx);
BOOL FrtCmd_005(FrontierScriptContext *ctx);
BOOL ov80_0222BF5C(FrontierScriptContext *ctx);

BOOL FrtCmd_004(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    u16 sceneID = FrontierScript_ReadVar(ctx);
    u16 offsetID = FrontierScript_ReadVar(ctx);

    sub_02096854(scriptMan->frontier, sceneID, offsetID);
    FrontierScriptContext_Stop(ctx);

    return 0;
}

BOOL FrtCmd_005(FrontierScriptContext *ctx) {
    u16 frames = FrontierScriptContext_ReadHalfWord(ctx);
    u16 countdownVarID = FrontierScriptContext_ReadHalfWord(ctx);

    u16 *countdownVar = ov80_0222BE24(ctx, countdownVarID);
    *countdownVar = frames;
    ctx->data[0] = countdownVarID;
    FrontierScriptContext_Pause(ctx, ov80_0222BF5C);
    return 1;
}

BOOL ov80_0222BF5C(FrontierScriptContext *ctx) {
    u16 *frames = ov80_0222BE24(ctx, ctx->data[0]);
    (*frames)--;
    return *frames == 0;
}

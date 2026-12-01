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
void FrontierScriptContext_Stop(FrontierScriptContext *ctx);
void sub_0209684C(BattleFrontier *frontier);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
#if defined(SDK_PORT) || defined(NONMATCHING)
void sub_02096854(BattleFrontier *frontier, s8 sceneID, s16 entryPointOffset);
#else
void sub_02096854(BattleFrontier *frontier, u16 sceneID, u16 entryPointOffset);
#endif
BOOL ov80_0222BEFC(FrontierScriptContext *ctx);

BOOL FrtCmd_002(FrontierScriptContext *ctx);
BOOL FrtCmd_003(FrontierScriptContext *ctx);

BOOL FrtCmd_002(FrontierScriptContext *ctx) {
    FrontierScriptContext_Stop(ctx);
    sub_0209684C(ctx->frontierSystem->frontier);

    return 0;
}

BOOL FrtCmd_003(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    u16 sceneID = FrontierScript_ReadVar(ctx);

    sub_02096854(scriptMan->frontier, sceneID, 0xffff);
    FrontierScriptContext_Pause(ctx, ov80_0222BEFC);

    return 1;
}

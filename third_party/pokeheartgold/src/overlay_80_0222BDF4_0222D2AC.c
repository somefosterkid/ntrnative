#include "global.h"

#include "system.h"
#include "touchscreen.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

BOOL ov80_0222D2AC(FrontierScriptContext *ctx);

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
BOOL ov80_0222D2EC(FrontierScriptContext *ctx);
BOOL FrtCmd_059(FrontierScriptContext *ctx);

BOOL ov80_0222D2AC(FrontierScriptContext *ctx) {
    if ((3 & gSystem.newKeys) || (System_GetTouchNew() != 0)) {
        return 1;
    }
    return 0;
}

BOOL FrtCmd_059(FrontierScriptContext *ctx) {
    ctx->data[0] = FrontierScript_ReadVar(ctx);
    FrontierScriptContext_Pause(ctx, ov80_0222D2EC);

    return 1;
}

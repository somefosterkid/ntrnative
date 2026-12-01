#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "pm_string.h"
#include "unk_02005D10.h"
#include "frontier/frontier_script_context.h"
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
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
static BOOL ov80_022353D0(FrontierScriptContext *ctx);

BOOL FrtCmd_086(FrontierScriptContext *ctx);
BOOL FrtCmd_087(FrontierScriptContext *ctx);
static BOOL ov80_022353D0(FrontierScriptContext *ctx);

BOOL FrtCmd_086(FrontierScriptContext *ctx) {
    StopSE(FrontierScript_ReadVar(ctx), 0);
    return 0;
}

BOOL FrtCmd_087(FrontierScriptContext *ctx) {
    ctx->data[0] = FrontierScript_ReadVar(ctx);
    FrontierScriptContext_Pause(ctx, ov80_022353D0);

    return 1;
}

static BOOL ov80_022353D0(FrontierScriptContext *ctx) {
    return IsSEPlaying(ctx->data[0]) == 0;
}

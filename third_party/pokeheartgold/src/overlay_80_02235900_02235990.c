#include "global.h"

#include "frontier/frontier.h"
#include "overlay_80_wfcfacility_selector.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

s32 ov80_02235990(void ***arg0);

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
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
BOOL ov80_022359D4(FrontierScriptContext *ctx);
BOOL FrtCmd_202(FrontierScriptContext *ctx);

s32 ov80_02235990(void ***arg0) {
    WFCFacilitySelector *v0;

    v0 = Frontier_GetData(**arg0);
    if ((u32)v0->msgsReceived >= 2U) {
        v0->msgsReceived = 0U;
        return 1;
    }
    return 0;
}

BOOL FrtCmd_202(FrontierScriptContext *ctx) {
    ctx->data[0] = FrontierScriptContext_ReadHalfWord(ctx);
    FrontierScriptContext_Pause(ctx, ov80_022359D4);

    return 1;
}

#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_020379A0.h"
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
BOOL ov80_0222E198(FrontierScriptContext *ctx);

BOOL FrtCmd_203(FrontierScriptContext *ctx);

BOOL FrtCmd_203(FrontierScriptContext *ctx) {
    u16 syncNo = FrontierScript_ReadVar(ctx);

    ctx->data[0] = syncNo;

    sub_02037AC0(syncNo);
    FrontierScriptContext_Pause(ctx, ov80_0222E198);

    return 1;
}

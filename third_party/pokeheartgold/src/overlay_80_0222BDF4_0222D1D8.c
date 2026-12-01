#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_02035900.h"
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
static BOOL ov80_0222D200(FrontierScriptContext *ctx);

BOOL FrtCmd_053(FrontierScriptContext *ctx);
static BOOL ov80_0222D200(FrontierScriptContext *ctx);

BOOL FrtCmd_053(FrontierScriptContext *ctx) {
    u16 syncNo = FrontierScript_ReadVar(ctx);

    ctx->data[0] = syncNo;

    sub_02037AC0(syncNo);
    FrontierScriptContext_Pause(ctx, ov80_0222D200);

    return 1;
}

static BOOL ov80_0222D200(FrontierScriptContext *ctx) {
    int result;

    if (sub_02037454() < 2) {
        result = 1;
    } else {
        result = sub_02037B38(ctx->data[0]);
    }

    return result;
}

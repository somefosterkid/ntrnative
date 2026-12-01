#include "global.h"

#include "render_window.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

s32 FrtCmd_120(void **arg0);

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void BufferItemName(MessageFormat *template, u32 idx, u32 type);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
BOOL FrtCmd_121(FrontierScriptContext *ctx);

s32 FrtCmd_120(void **arg0) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    sub_0200F450((WaitingIcon *)((FrontierScriptManager *)(*arg0))->savingIcon);
#else
    sub_0200F450(*(WaitingIcon **)((u8 *)(*arg0) + 0x7C));
#endif
    return 0;
}

BOOL FrtCmd_121(FrontierScriptContext *ctx) {
    u8 templateArg = (*(ctx->scriptPtr++));
    u16 type = FrontierScript_ReadVar(ctx);

    BufferItemName(ctx->frontierSystem->strTemplate, templateArg, type);
    return 0;
}

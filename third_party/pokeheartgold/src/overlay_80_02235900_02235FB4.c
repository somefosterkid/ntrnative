#include "global.h"

#include "constants/heap.h"

#include "frontier/frontier.h"

#include "bg_window.h"
#include "pm_string.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "overlay_80_battle_arcade.h"
#include "unk_0204A3F4.h"

struct BattleArcade;
struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;

BOOL FrtCmd_182(FrontierScriptContext *ctx);

BOOL FrtCmd_182(FrontierScriptContext *ctx) {
    FrontierFieldSystem *frontierFsys = Frontier_GetData(ctx->frontierSystem->frontier);
    FrontierFieldSystem_Free(frontierFsys);

    return 0;
}

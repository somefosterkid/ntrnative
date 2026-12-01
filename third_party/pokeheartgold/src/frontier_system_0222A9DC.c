#include "global.h"

#include "constants/heap.h"

#include "frontier/frontier_script_context.h"

#include "bg_window.h"
#include "pm_string.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;

BOOL ov80_0222A9DC(FrontierScriptManager *scriptMan, FrontierScriptContext *ctx);

BOOL ov80_0222A9DC(FrontierScriptManager *scriptMan, FrontierScriptContext *ctx) {
    for (int i = 0; i < ((int)(sizeof(scriptMan->ctx) / sizeof(*(scriptMan->ctx)))); i++) {
        if (scriptMan->ctx[i] == 0L) {
            scriptMan->ctx[i] = ctx;
            scriptMan->numSetContexts++;
            return 1;
        }
    }

    ((0) ? (void)0 : GF_AssertFail());
    return 0;
}

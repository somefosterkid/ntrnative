#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "heap.h"
#include "pm_string.h"
#include "msgdata.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"

struct BattleFrontier;

struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct Menu;

struct MsgData;

struct MessageFormat;

typedef struct BattleFrontier BattleFrontier;


void DestroyMsgData(MsgData *loader);





void ov80_0222AA0C(FrontierScriptManager *scriptMan, FrontierScriptContext *ctx);

void ov80_0222AA0C(FrontierScriptManager *scriptMan, FrontierScriptContext *ctx) {
    if (ctx->msgLoader != scriptMan->msgLoader) {
        DestroyMsgData(ctx->msgLoader);
    }

    if (ctx->scripts != scriptMan->script) {
        Heap_Free(ctx->scripts);
    }

    Heap_Free(ctx);
}

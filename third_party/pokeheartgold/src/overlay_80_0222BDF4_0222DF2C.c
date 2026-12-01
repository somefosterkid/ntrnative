#include "global.h"

#include "frontier/frontier_script_context.h"

BOOL ov80_0222DF3C(FrontierScriptContext *ctx);
BOOL FrtCmd_079(FrontierScriptContext *usageContext);

BOOL FrtCmd_079(FrontierScriptContext *usageContext) {
    FrontierScriptContext_Pause(usageContext, ov80_0222DF3C);
    return 1;
}

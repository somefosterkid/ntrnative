#include "global.h"

#include "frontier/frontier_script_context.h"

BOOL ov80_0222C200(FrontierScriptContext *ctx);
BOOL FrtCmd_020(FrontierScriptContext *usageContext);

BOOL FrtCmd_020(FrontierScriptContext *usageContext) {
    FrontierScriptContext_Pause(usageContext, ov80_0222C200);
    return 1;
}

#include "global.h"

#include "frontier/frontier_script_context.h"

BOOL ov80_02235408(FrontierScriptContext *ctx);
BOOL FrtCmd_089(FrontierScriptContext *usageContext);

BOOL FrtCmd_089(FrontierScriptContext *usageContext) {
    FrontierScriptContext_Pause(usageContext, ov80_02235408);
    return 1;
}

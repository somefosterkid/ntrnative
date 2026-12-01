#include "global.h"

#include "frontier/frontier_script_context.h"

#include "unk_02005D10.h"

BOOL ov80_02235408(FrontierScriptContext *ctx);

BOOL ov80_02235408(FrontierScriptContext *ctx) {
    return IsFanfarePlaying() == 0;
}

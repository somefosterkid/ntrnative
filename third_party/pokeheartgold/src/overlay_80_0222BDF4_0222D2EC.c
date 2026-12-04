#include "global.h"

#include "system.h"
#include "touchscreen.h"
#include "frontier/overlay_80_0222BDF4.h"

s32 ov80_0222D2EC(FrontierScriptContext *arg0);

s32 FrtCmd_060(FrontierScriptContext *arg0);

s32 ov80_0222D2EC(FrontierScriptContext *arg0) {
    if ((3 & gSystem.newKeys) || (System_GetTouchNew() != 0)) {
        return 1;
    }
    arg0->data[0] = (u16)(arg0->data[0] - 1);
    if (arg0->data[0] == 0) {
        return 1;
    }
    return 0;
}

s32 FrtCmd_060(FrontierScriptContext *ctx) {
    FrontierScript_ReadVarPtr(ctx);
    return 1;
}

#include "global.h"

#include "frontier/frontier_map.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_system.h"

#include "bg_window.h"
#include "render_window.h"

void ov80_0222E2B8(FrontierScriptManager *scriptMan);

void ov80_0222E2B8(FrontierScriptManager *scriptMan) {
    FrontierGraphics *pFVar1;

    pFVar1 = FrontierSystem_GetFrontierMap(scriptMan);
    if (scriptMan->isMsgBoxOpen == 0) {
        AddWindowParameterized(pFVar1->bgConfig, &scriptMan->msgWindow, 1, 2, 0x13, 0x1b, 4, 0xd, 0x36d);
        FillWindowPixelBuffer(&scriptMan->msgWindow, 0xf);
        DrawFrameAndWindow2(&scriptMan->msgWindow, 0, 0x3e2, 0xb);
        scriptMan->isMsgBoxOpen = 1;
        return;
    }
    FillWindowPixelBuffer(&scriptMan->msgWindow, 0xf);
    return;
}

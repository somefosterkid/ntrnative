#include "global.h"

#include "render_text.h"
#include "text.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "font.h"
#include "pm_string.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

void ov80_0222E344(void *arg0, enum Font arg1, u32 arg2, s32 arg3, s32 arg4);

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void ClearFrameAndWindow2(Window *window, u8 skipTransfer);
void ov80_0222E38C(FrontierScriptManager *scriptMan);

void ov80_0222E344(void *arg0, enum Font fontId, u32 textSpeed, s32 enable, s32 param) {
    TextFlags_SetCanABSpeedUpPrint(enable);
    TextFlags_SetAutoScrollParam(param);
    if ((textSpeed == 0) || (textSpeed == 0xFF)) {
        TextFlags_SetCanTouchSpeedUpPrint(0);
    } else {
        TextFlags_SetCanTouchSpeedUpPrint(1);
    }
    ((FrontierScriptManager *)arg0)->printerID = AddTextPrinterParameterized(&((FrontierScriptManager *)arg0)->msgWindow, fontId, ((FrontierScriptManager *)arg0)->string, 0U, 0U, textSpeed, NULL);
}

void ov80_0222E38C(FrontierScriptManager *scriptMan) {
    ((scriptMan->isMsgBoxOpen == 1) ? (void)0 : GF_AssertFail());

    ClearFrameAndWindow2(&scriptMan->msgWindow, 0);
    RemoveWindow(&scriptMan->msgWindow);

    scriptMan->isMsgBoxOpen = 0;
}

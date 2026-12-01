#include "global.h"

#include "screen_fade.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct JournalManager;
enum JournalState {
    JOURNAL_STATE_OPEN = 0,
    JOURNAL_STATE_HANDLE_INPUT,
    JOURNAL_STATE_TURN_LEFT,
    JOURNAL_STATE_TURN_RIGHT,
    JOURNAL_STATE_CLOSE,
};
typedef struct JournalManager JournalManager;


struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
u16 *ov80_0222BE24(FrontierScriptContext *ctx, u16 varID);
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
FrontierMenuManager *ov80_0222E558(FrontierScriptManager *scriptMan, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, MessageFormat *strTemplate, MsgData *msgLoader);
void ov80_0222E5A8(FrontierMenuManager *menuManager, u32 entryID, u32 altTextEntryID, u32 index);
void ov80_0222E5A8(FrontierMenuManager *menuManager, u32 entry, u32 altTextEntryID, u32 index);
BOOL FrtCmd_021(FrontierScriptContext *ctx);
BOOL FrtCmd_022(FrontierScriptContext *ctx);
BOOL FrtCmd_023(FrontierScriptContext *ctx);
BOOL FrtCmd_024(FrontierScriptContext *ctx);

BOOL ov80_0222C200(FrontierScriptContext *ctx);

BOOL ov80_0222C200(FrontierScriptContext *ctx) {
    if (IsPaletteFadeFinished() == 1) {
        return JOURNAL_STATE_HANDLE_INPUT;
    }

    return JOURNAL_STATE_OPEN;
}

BOOL FrtCmd_021(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    u8 anchorX = (*(ctx->scriptPtr++));
    u8 anchorY = (*(ctx->scriptPtr++));
    u8 initialCursorPos = (*(ctx->scriptPtr++));
    u8 canExitWithB = (*(ctx->scriptPtr++));
    u16 selectedOptionVar = FrontierScriptContext_ReadHalfWord(ctx);

    scriptMan->menuMan = ov80_0222E558(scriptMan, anchorX, anchorY, initialCursorPos, canExitWithB, ov80_0222BE24(ctx, selectedOptionVar), scriptMan->strTemplate, 0L);
    ctx->data[0] = selectedOptionVar;

    return 1;
}

BOOL FrtCmd_022(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;
    u8 anchorX = (*(ctx->scriptPtr++));
    u8 anchorY = (*(ctx->scriptPtr++));
    u8 initialCursorPos = (*(ctx->scriptPtr++));
    u8 canExitWithB = (*(ctx->scriptPtr++));
    u16 selectedOptionVar = FrontierScriptContext_ReadHalfWord(ctx);

    scriptMan->menuMan = ov80_0222E558(scriptMan, anchorX, anchorY, initialCursorPos, canExitWithB, ov80_0222BE24(ctx, selectedOptionVar), scriptMan->strTemplate, ctx->msgLoader);
    ctx->data[0] = selectedOptionVar;

    return 1;
}

BOOL FrtCmd_023(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;

    u16 entryID = FrontierScriptContext_ReadHalfWord(ctx);
    u16 descriptionID = 0xff;
    u16 index = FrontierScriptContext_ReadHalfWord(ctx);

    ov80_0222E5A8(scriptMan->menuMan, entryID, descriptionID, index);
    return 0;
}

BOOL FrtCmd_024(FrontierScriptContext *ctx) {
    FrontierScriptManager *scriptMan = ctx->frontierSystem;

    u16 entryID = FrontierScriptContext_ReadHalfWord(ctx);
    u16 descriptionID = FrontierScriptContext_ReadHalfWord(ctx);
    u16 index = FrontierScriptContext_ReadHalfWord(ctx);

    ov80_0222E5A8(scriptMan->menuMan, entryID, descriptionID, index);
    return 0;
}

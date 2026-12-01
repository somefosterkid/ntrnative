#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierMessageOptions;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void FrontierScriptContext_Call(FrontierScriptContext *ctx, const u8 *ptr);
u32 FrontierScriptContext_ReadWord(FrontierScriptContext *ctx);
extern const u8 ov80_0223B9D8[6][3];
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
typedef struct FrontierMessageOptions FrontierMessageOptions;
struct FrontierMessageOptions {
    u8 renderDelay;
    u8 scrollFlags;
    u8 font;
    u8 unused;
};
void ov80_0222E268(FrontierScriptManager *scriptMan, const MsgData *msgLoader, u32 messageID, u8 canSpeedUp, FrontierMessageOptions *msgOptions);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
BOOL ov80_0222C17C(FrontierScriptContext *ctx);

BOOL FrtCmd_014(FrontierScriptContext *ctx);
BOOL FrtCmd_015(FrontierScriptContext *ctx);
BOOL FrtCmd_016(FrontierScriptContext *ctx);
BOOL FrtCmd_017(FrontierScriptContext *ctx);

BOOL FrtCmd_014(FrontierScriptContext *ctx) {
    u8 condition = (*(ctx->scriptPtr++));
    s32 offset = FrontierScriptContext_ReadWord(ctx);
    if (ov80_0223B9D8[condition][ctx->unk_8C] == 1) {
        FrontierScriptContext_Call(ctx, ctx->scriptPtr + offset);
    }
    return 0;
}

BOOL FrtCmd_015(FrontierScriptContext *ctx) {
    FrontierMessageOptions printParams;
    u16 messageID = FrontierScriptContext_ReadHalfWord(ctx);

    printParams.renderDelay = 0;
    printParams.scrollFlags = 0;
    printParams.font = FONT_MESSAGE;
    printParams.unused = 0;

    ov80_0222E268(ctx->frontierSystem, ctx->msgLoader, messageID, 0, &printParams);

    return 0;
}

BOOL FrtCmd_016(FrontierScriptContext *ctx) {
    u16 messageID = FrontierScriptContext_ReadHalfWord(ctx);

    ov80_0222E268(ctx->frontierSystem, ctx->msgLoader, messageID, 0, 0L);
    FrontierScriptContext_Pause(ctx, ov80_0222C17C);
    return 1;
}

BOOL FrtCmd_017(FrontierScriptContext *ctx) {
    u16 messageID = FrontierScriptContext_ReadHalfWord(ctx);

    ov80_0222E268(ctx->frontierSystem, ctx->msgLoader, messageID, 1, 0L);
    FrontierScriptContext_Pause(ctx, ov80_0222C17C);
    return 1;
}

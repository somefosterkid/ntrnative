#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "sys_task.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;

struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct Menu;

struct MsgData;

struct MessageFormat;

typedef struct BattleFrontier BattleFrontier;

typedef struct Menu Menu;

void ov80_0222C03C(FrontierScriptContext *ctx, const u8 *ptr);

u32 FrontierScriptContext_ReadWord(FrontierScriptContext *ctx);

BOOL FrtCmd_010(FrontierScriptContext *ctx);

extern const u8 ov80_0223B9D8[6][3];
void FrontierScriptContext_Call(FrontierScriptContext *ctx, const u8 *ptr);
BOOL FrtCmd_011(FrontierScriptContext *ctx);
BOOL FrtCmd_012(FrontierScriptContext *ctx);

BOOL FrtCmd_010(FrontierScriptContext *ctx) {
    s32 offset = FrontierScriptContext_ReadWord(ctx);
    ov80_0222C03C(ctx, ctx->scriptPtr + offset);
    return 0;
}

BOOL FrtCmd_011(FrontierScriptContext *ctx) {
    u8 condition = (*(ctx->scriptPtr++));
    s32 offset = FrontierScriptContext_ReadWord(ctx);
    if (ov80_0223B9D8[condition][ctx->unk_8C] == 1) {
        ov80_0222C03C(ctx, ctx->scriptPtr + offset);
    }
    return 0;
}

BOOL FrtCmd_012(FrontierScriptContext *ctx) {
    s32 offset = FrontierScriptContext_ReadWord(ctx);
    FrontierScriptContext_Call(ctx, ctx->scriptPtr + offset);
    return 0;
}

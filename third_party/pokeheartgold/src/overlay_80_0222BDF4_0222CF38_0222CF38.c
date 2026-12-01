#include "global.h"
#include "constants/heap.h"
#include "string_util.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;

struct BgConfig;

struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct ListMenu2D;

struct MsgData;

struct String;

struct MessageFormat;

typedef struct BattleFrontier BattleFrontier;

enum CharsetMode {

    CHARSET_MODE_JP,

    CHARSET_MODE_EN,
};

typedef struct ListMenu2D ListMenu2D;


u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);

u16 ov80_0222CF6C(u32 number);

BOOL FrtCmd_122(FrontierScriptContext *ctx);

BOOL FrtCmd_122(FrontierScriptContext *ctx) {
    u8 templateArg = (*(ctx->scriptPtr++));
    u16 number = FrontierScript_ReadVar(ctx);

    BufferIntegerAsString(ctx->frontierSystem->strTemplate, templateArg, number, ov80_0222CF6C(number), PRINTING_MODE_RIGHT_ALIGN, CHARSET_MODE_EN);
    return 0;
}

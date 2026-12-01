#include "global.h"

#include "frontier_launch.h"

#include "constants/heap.h"

#include "bag_cursor.h"
#include "bg_window.h"
#include "options.h"
#include "overlay_42.h"
#include "pm_string.h"
#include "save.h"
#include "sys_task.h"
#include "overlay_80_field_frontier_dto.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;
struct FieldFrontierDTO;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct JournalEntry;
struct Menu;
struct MsgData;
struct MessageFormat;
struct PlayerProfile;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
typedef struct JournalEntry JournalEntry;
PlayerProfile *Save_PlayerData_GetProfile(SaveData *saveData);
PlayerProfile *sub_02034818(int netId);
u16 sub_0203769C(void);
void BufferMoveName(MessageFormat *template, u32 idx, u32 type);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);

u16 ov80_0222CF6C(u32 number);
BOOL FrtCmd_123(FrontierScriptContext *ctx);
BOOL FrtCmd_124(FrontierScriptContext *ctx);
BOOL FrtCmd_125(FrontierScriptContext *ctx);

u16 ov80_0222CF6C(u32 number) {
    if (number / 10 == 0) {
        return 1;
    } else if (number / 100 == 0) {
        return 2;
    } else if (number / 1000 == 0) {
        return 3;
    } else if (number / 10000 == 0) {
        return 4;
    } else if (number / 100000 == 0) {
        return 5;
    } else if (number / 1000000 == 0) {
        return 6;
    } else if (number / 10000000 == 0) {
        return 7;
    } else if (number / 100000000 == 0) {
        return 8;
    }

    return 1;
}

BOOL FrtCmd_123(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    u8 templateArg = (*(ctx->scriptPtr++));

    BufferPlayersName(ctx->frontierSystem->strTemplate, templateArg, Save_PlayerData_GetProfile(fieldData->saveData));
    return 0;
}

BOOL FrtCmd_124(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    u8 templateArg = (*(ctx->scriptPtr++));

    BufferPlayersName(ctx->frontierSystem->strTemplate, templateArg, sub_02034818(sub_0203769C() ^ 1));
    return 0;
}

BOOL FrtCmd_125(FrontierScriptContext *ctx) {
    u8 templateArg = (*(ctx->scriptPtr++));
    u16 type = FrontierScript_ReadVar(ctx);

    BufferMoveName(ctx->frontierSystem->strTemplate, templateArg, type);
    return 0;
}

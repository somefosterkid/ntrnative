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
#include "frontier_graphics.h"
#include "game_stats.h"

struct BattleFrontier;
struct FrontierGraphics;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct GameStats;
struct JournalEntry;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
GameStats *Save_GameStats_Get(SaveData *saveData);
typedef struct JournalEntry JournalEntry;
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
u32 GameStats_Add(GameStats *records, int id, u32 toAdd);

BOOL ov80_0222E05C(FrontierScriptContext *ctx);
BOOL FrtCmd_072(FrontierScriptContext *ctx);
BOOL FrtCmd_073(FrontierScriptContext *ctx);
BOOL FrtCmd_074(FrontierScriptContext *ctx);

BOOL ov80_0222E05C(FrontierScriptContext *ctx) {
    (void)(sub_0209680C(ctx->frontierSystem->frontier));

    return ctx->data[0] == 1;
}

BOOL FrtCmd_072(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData;
    u16 scoreID = FrontierScriptContext_ReadHalfWord(ctx);

    fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    GameStats_Inc(Save_GameStats_Get(fieldData->saveData), scoreID);

    return 0;
}

BOOL FrtCmd_073(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData;
    u16 recordID = FrontierScriptContext_ReadHalfWord(ctx);
    u16 value = FrontierScript_ReadVar(ctx);

    fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    GameStats_Add(Save_GameStats_Get(fieldData->saveData), recordID, value);

    return 0;
}

BOOL FrtCmd_074(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData;
    u16 scoreID = FrontierScriptContext_ReadHalfWord(ctx);

    fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    GameStats_AddScore(Save_GameStats_Get(fieldData->saveData), scoreID);

    return 0;
}

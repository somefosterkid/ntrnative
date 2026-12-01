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
#include "save_frontier.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct JournalEntry;
struct Menu;
struct MsgData;
struct MessageFormat;
struct WifiBattleTowerRecord;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
void BufferTypeName(MessageFormat *template, u32 idx, u32 type);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
typedef struct JournalEntry JournalEntry;
u16 *FrontierScript_ReadVarPtr(FrontierScriptContext *ctx);
u16 FrontierData_BattlePointAction(WifiBattleTowerRecord *record, u16 value, int func);
WifiBattleTowerRecord *Save_FrontierData_Get(SaveData *saveData);

BOOL FrtCmd_127(FrontierScriptContext *ctx);
BOOL FrtCmd_128(FrontierScriptContext *ctx);
BOOL FrtCmd_129(FrontierScriptContext *ctx);

BOOL FrtCmd_127(FrontierScriptContext *ctx) {
    u8 templateArg = (*(ctx->scriptPtr++));
    u16 type = FrontierScript_ReadVar(ctx);

    BufferTypeName(ctx->frontierSystem->strTemplate, templateArg, type);
    return 0;
}

BOOL FrtCmd_128(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    u8 templateArg = (*(ctx->scriptPtr++));

    BufferRivalsName(ctx->frontierSystem->strTemplate, templateArg, fieldData->saveData);
    return 0;
}

BOOL FrtCmd_129(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    u16 *destVar = FrontierScript_ReadVarPtr(ctx);

    *destVar = FrontierData_BattlePointAction(Save_FrontierData_Get(fieldData->saveData), 0, 0);
    return 0;
}

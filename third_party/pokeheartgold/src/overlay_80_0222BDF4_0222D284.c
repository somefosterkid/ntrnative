#include "global.h"

#include "frontier_launch.h"

#include "constants/heap.h"

#include "bag_cursor.h"
#include "bg_window.h"
#include "options.h"
#include "overlay_42.h"
#include "party.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "save.h"
#include "sys_task.h"
#include "use_item_on_mon.h"
#include "overlay_80_field_frontier_dto.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct JournalEntry;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
typedef struct JournalEntry JournalEntry;
BOOL ov80_0222D2AC(FrontierScriptContext *ctx);
BOOL FrtCmd_057(FrontierScriptContext *ctx);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
BOOL FrtCmd_058(FrontierScriptContext *usageContext);

BOOL FrtCmd_057(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    HealParty(SaveArray_Party_Get(fieldData->saveData));
    return 0;
}

BOOL FrtCmd_058(FrontierScriptContext *usageContext) {
    FrontierScriptContext_Pause(usageContext, ov80_0222D2AC);
    return 1;
}

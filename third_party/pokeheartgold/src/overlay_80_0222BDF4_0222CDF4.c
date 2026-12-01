#include "global.h"

#include "frontier_launch.h"

#include "frontier/overlay_80.h"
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

s32 FrtCmd_111(void);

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
u16 *FrontierScript_ReadVarPtr(FrontierScriptContext *ctx);
typedef struct JournalEntry JournalEntry;
BOOL sub_0202FD28(SaveData *saveData, int param1, int *param2, int param3);
BOOL FrtCmd_112(FrontierScriptContext *ctx);

s32 FrtCmd_111(void) {
    sub_0202FC24();
    return 0;
}

BOOL FrtCmd_112(FrontierScriptContext *ctx) {
    int v0;
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    u16 *v2 = FrontierScript_ReadVarPtr(ctx);

    *v2 = sub_0202FD28(fieldData->saveData, 11, &v0, 0);
    return 0;
}

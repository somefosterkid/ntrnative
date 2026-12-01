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
#include "unk_0202C034.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct JournalEntry;
struct Menu;
struct MsgData;
struct MessageFormat;
struct WiFiList;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
int ov00_021E6EBC(void);
typedef struct JournalEntry JournalEntry;
WiFiList *sub_0202C6F4(SaveData *saveData);

BOOL FrtCmd_183(FrontierScriptContext *ctx);

BOOL FrtCmd_183(FrontierScriptContext *ctx) {
    FieldFrontierDTO *fieldData = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    WiFiList *wiFiList = sub_0202C6F4(fieldData->saveData);

    sub_0202C4B0(wiFiList, ov00_021E6EBC());
    return 0;
}

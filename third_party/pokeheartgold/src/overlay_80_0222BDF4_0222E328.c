#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "pm_string.h"
#include "message_format.h"
#include "frontier/frontier_script_manager.h"

struct BattleFrontier;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct Menu;
typedef struct BattleFrontier BattleFrontier;
typedef struct Menu Menu;
typedef struct FrontierMenuManager FrontierMenuManager;

void ov80_0222E328(FrontierScriptManager *scriptMan, MsgData *msgLoader, u32 entryID);

void ov80_0222E328(FrontierScriptManager *scriptMan, MsgData *msgLoader, u32 entryID) {
    ReadMsgDataIntoString(msgLoader, entryID, scriptMan->fmtString);
    StringExpandPlaceholders(scriptMan->strTemplate, scriptMan->string, scriptMan->fmtString);
}

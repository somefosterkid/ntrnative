#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "pm_string.h"
#include "sys_task.h"
#include "list_menu.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;
struct ColoredArrow;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct ListMenu;
struct Menu;
struct MsgData;
struct MessageFormat;
typedef struct BattleFrontier BattleFrontier;
typedef struct ColoredArrow ColoredArrow;
typedef void (*CursorCallback)(ListMenu *menu, u32 index, u8 onInit);
typedef void (*PrintCallback)(ListMenu *menu, u32 index, u8 yOffset);
typedef struct MenuTemplate {
    ListMenuItem *choices;
    Window *window;
    u8 fontID;
    u8 xSize;
    u8 ySize;
    u8 lineSpacing : 4;
    u8 suppressCursor : 2;
    u8 loopAround : 2;
} MenuTemplate;
typedef struct Menu Menu;
void ov80_0222EE14(FrontierMenuManager *menuManager, u16 entryID, u32 printerDelay);

void ov80_0222E8FC(FrontierMenuManager *menuManager);

void ov80_0222E8FC(FrontierMenuManager *menuManager) {
    u8 cursorPos = Get2dMenuSelection(menuManager->menu);

    if (menuManager->choicesAltTextEntryIDs[cursorPos] != 0xFF) {
        ov80_0222EE14(menuManager, menuManager->choicesAltTextEntryIDs[cursorPos], 0);
    }
}

#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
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
void ov80_0222E450(FrontierScriptManager *scriptMan, FrontierMenuManager *menuManager, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, MessageFormat *strTemplate, MsgData *msgLoader);

FrontierMenuManager *ov80_0222E558(FrontierScriptManager *scriptMan, u8 anchorX, u8 anchorY, u8 initalCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, MessageFormat *strTemplate, MsgData *msgLoader);

FrontierMenuManager *ov80_0222E558(FrontierScriptManager *scriptMan, u8 anchorX, u8 anchorY, u8 initalCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, MessageFormat *strTemplate, MsgData *msgLoader) {
    FrontierMenuManager *menuManager = Heap_Alloc(scriptMan->heapID, sizeof(FrontierMenuManager));

    if (menuManager == 0L) {
        return 0L;
    }

    memset(menuManager, 0, sizeof(FrontierMenuManager));

    ov80_0222E450(scriptMan, menuManager, anchorX, anchorY, initalCursorPos, canExitWithB, selectedOptionPtr, strTemplate, msgLoader);

    return menuManager;
}

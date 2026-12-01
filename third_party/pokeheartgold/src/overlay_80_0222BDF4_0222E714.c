#include "global.h"
struct FrontierMenuManager;

#include "font.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "sys_task.h"
#include "list_menu.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"

s32 ov80_0222E714(struct FrontierMenuManager *arg0);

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
void ov80_0222E754(FrontierMenuManager *menuManager);

s32 ov80_0222E714(FrontierMenuManager *arg0) {
    String *string;
    s32 v1;
    u32 v0;
    u32 v3;

    v3 = 0;
    v1 = 0;
    if ((s32) arg0->optionCount > 0) {
loop_2:
        string = ((String *)arg0->menuChoiceStrings[v1].text);
        if (string != NULL) {
            v0 = FontID_String_GetWidth(FONT_SYSTEM, string, 0U);
            if (v3 < v0) {
                v3 = v0;
            }
            v1 += 1;
            if (v1 < (s32) arg0->optionCount) {
                goto loop_2;
            }
        }
    }
    return v3 + 0xC;
}

void ov80_0222E754(FrontierMenuManager *menuManager) {
    menuManager->menuTemplate.items = menuManager->menuChoiceStrings;
    menuManager->menuTemplate.window = &menuManager->window;
    menuManager->menuTemplate.fontId = FONT_SYSTEM;
    menuManager->menuTemplate.itemsWide = 1;
    menuManager->menuTemplate.itemsHigh = menuManager->optionCount;
    menuManager->menuTemplate.yTop = 0;
    menuManager->menuTemplate.cursorType = 0;

    if (menuManager->optionCount >= 4) {
        menuManager->menuTemplate.enableWrap = 1;
    } else {
        menuManager->menuTemplate.enableWrap = 0;
    }
}

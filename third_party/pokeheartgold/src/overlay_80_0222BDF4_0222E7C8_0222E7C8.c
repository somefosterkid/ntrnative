#include "global.h"
#include "sys_task.h"
#include "frontier_graphics.h"
#include "constants/heap.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "screen_fade_internal.h"
#include "font.h"
#include "msgdata.h"
#include "list_menu_items.h"
#include "list_menu.h"
#include "frontier/frontier_script_context.h"
#include "frontier/frontier_script_manager.h"
#include "list_menu_2d.h"
#include "frontier/frontier_menu_manager.h"

struct BattleFrontier;

struct ListMenuCursor;

struct FrontierGraphics;

struct FrontierMenuManager;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct ListMenu;

struct ListMenuTemplate;

struct ListMenu2D;

struct ListMenu2DTemplate;

struct MsgData;

struct Pokemon;

struct String;

struct ListMenuItem;

struct MessageFormat;

struct SysTask;

struct Window;

typedef struct BattleFrontier BattleFrontier;

typedef struct ListMenuCursor ListMenuCursor;


BOOL IsPaletteFadeFinished(void);

void ov80_0222E88C(FrontierMenuManager *menuManager);

void ov80_0222E8FC(FrontierMenuManager *menuManager);

void PrintMessage(FrontierScriptManager *scriptMan, enum Font font, int renderDelay, BOOL canSpeedUp, int autoScroll);

void ov80_0222F030(FrontierGraphics *param0, Pokemon *param1, enum HeapID heapID, int param3, int param4, int param5, int param6, int param7, int param8, u16 param9);

void ov80_0222E7C8(SysTask *task, void *data);

BOOL System_GetTouchNew(void);


void ov80_0222E7C8(SysTask *task, void *data) {
    FrontierMenuManager *menuManager = data;

    if (menuManager->sysTaskDelay != 0) {
        menuManager->sysTaskDelay--;
        return;
    }

    if (!IsPaletteFadeFinished()) {
        return;
    }

    u32 selectedEntry = Handle2dMenuInput(menuManager->menu);
    if (selectedEntry == -1 && System_GetTouchNew() == 1) {
        selectedEntry = Get2dMenuSelection(menuManager->menu);
    }

    if ((gSystem.newAndRepeatedKeys & (0x0040)) || (gSystem.newAndRepeatedKeys & (0x0080)) || (gSystem.newAndRepeatedKeys & (0x0020)) || (gSystem.newAndRepeatedKeys & (0x0010))) {
        ov80_0222E8FC(menuManager);
    }

    if (*menuManager->selectedOptionPtr == 0xeedd) {
        ov80_0222E88C(data);
    } else {
        switch (selectedEntry) {
        case -1:
            break;
        case -2:
            if (menuManager->canExitWithB == 1) {
                *menuManager->selectedOptionPtr = -2;
                ov80_0222E88C(data);
            }
            break;
        default:
            *menuManager->selectedOptionPtr = selectedEntry;
            ov80_0222E88C(data);
            break;
        }
    }
}

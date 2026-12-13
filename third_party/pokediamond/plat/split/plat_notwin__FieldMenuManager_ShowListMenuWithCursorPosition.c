/* FieldMenuManager_ShowListMenuWithCursorPosition: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_menu.h"
#include "applications/easy_chat/defs.h"
#include "bg_window.h"
#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "field/field_system.h"
#include "list_menu.h"
#include "render_window.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void FieldMenuManager_ShowListMenuWithCursorPosition(FieldMenuManager *menuManager);
u32 CalcListMenuWidth(FieldMenuManager *menuManager);
void FieldMenuManager_InitListMenuTemplate(FieldMenuManager *menuManager);
void FieldMenuManager_UpdateListMenuAltText(FieldMenuManager *menuManager);
void ListMenuSysTaskCallback(SysTask *sysTask, void *param);

void FieldMenuManager_ShowListMenuWithCursorPosition(FieldMenuManager *menuManager)
{
    u32 menuWidth = CalcListMenuWidth(menuManager);

    /* FieldSystem: D/P inlines PixelToTiles (round up to 8px tiles) */
    if ((menuWidth & 7) == 0) {
        menuWidth = menuWidth >> 3;
    } else {
        menuWidth = (menuWidth >> 3) + 1;
    }

    if (menuManager->anchorRight) {
        menuManager->anchorX -= menuWidth;
    }

    if (menuManager->anchorBottom) {
        if (menuManager->optionsCount > 8) {
            menuManager->anchorY -= 8 * 2;
        } else {
            menuManager->anchorY -= menuManager->optionsCount * 2;
        }
    }

    if (menuManager->optionsCount > 8) {
        Window_Add(menuManager->fieldSystem->bgConfig, &menuManager->menuWindow, BG_LAYER_MAIN_3, menuManager->anchorX, menuManager->anchorY, menuWidth, 8 * 2, 13, (1 + (10 * 4)) + (10 * 2));
    } else {
        Window_Add(menuManager->fieldSystem->bgConfig, &menuManager->menuWindow, BG_LAYER_MAIN_3, menuManager->anchorX, menuManager->anchorY, menuWidth, menuManager->optionsCount * 2, 13, (1 + (10 * 4)) + (10 * 2));
    }

    LoadStandardWindowGraphics(menuManager->fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_SYSTEM, HEAP_ID_FIELD1);
    Window_DrawStandardFrame(&menuManager->menuWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    FieldMenuManager_InitListMenuTemplate(menuManager);
    menuManager->listMenu = ListMenu_New((const ListMenuTemplate *)&menuManager->listMenuTemplate, 0, menuManager->initialCursorPos, HEAP_ID_FIELD1);

    FieldMenuManager_UpdateListMenuAltText(menuManager);

    menuManager->sysTask = SysTask_Start(ListMenuSysTaskCallback, menuManager, 0);
}

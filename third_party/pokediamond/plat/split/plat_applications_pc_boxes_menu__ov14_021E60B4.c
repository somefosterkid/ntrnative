#include "applications/pc_boxes/menu.h"

#include <nitro.h>

#include "constants/items.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"

#include "pc_boxes.h"
#include "sound_playback.h"
#include "system.h"

void BoxMenu_ClearMenuItems(BoxMenu *menu);
void BoxMenu_AddMenuItem(BoxMenu *menu, enum BoxMenuItem menuItem);

void BoxMenu_FillYesNo(BoxApplication *boxApp, u32 menuItemIndex);

void BoxMenu_FillTopLevelMenuItems(BoxApplication *boxApp);

void BoxMenu_FillItemsMenu(BoxApplication *boxApp);

void BoxMenu_FillHeaderMenu(BoxApplication *boxApp);

void BoxMenu_FillWallpaperMenu(BoxApplication *boxApp, enum BoxMenuItem menuItem);

void BoxMenu_FillWallpaperSelectionMenu(BoxApplication *boxApp, enum BoxMenuItem menuItem);

void BoxMenu_FillMarkingsMenu(BoxApplication *boxApp)
{
    BoxMenu *menu = &(boxApp->boxMenu);
    BoxMenu_ClearMenuItems(menu);

    menu->unread_23 = 4;
    menu->markings = boxApp->pcMonPreview.markings;

    BoxMenu_AddMenuItem(menu, BOX_MENU_CIRCLE);
    BoxMenu_AddMenuItem(menu, BOX_MENU_TRIANGLE);
    BoxMenu_AddMenuItem(menu, BOX_MENU_SQUARE);
    BoxMenu_AddMenuItem(menu, BOX_MENU_HEART);
    BoxMenu_AddMenuItem(menu, BOX_MENU_STAR);
    BoxMenu_AddMenuItem(menu, BOX_MENU_DIAMOND);
    BoxMenu_AddMenuItem(menu, BOX_MENU_CONFIRM);
    BoxMenu_AddMenuItem(menu, BOX_MENU_MARK_CANCEL);
}

void BoxMenu_ToggleMarking(BoxApplication *boxApp, u32 marking)
{
    BoxMenu *menu = &(boxApp->boxMenu);
    menu->markings ^= (1 << marking);
}

void BoxMenu_ClearMenuItems(BoxMenu *menu)
{
    menu->totalMenuItems = 0;
    menu->selectedMenuItemIndex = 0;
}

void BoxMenu_AddMenuItem(BoxMenu *menu, enum BoxMenuItem menuItem)
{
    if (menu->totalMenuItems < MAX_MENU_ITEMS) {
        menu->menuItems[menu->totalMenuItems++] = menuItem;
    }
}

enum BoxMenuItem BoxMenu_GetMenuNavigation(BoxApplication *boxApp)
{
    BoxMenu *menu = &(boxApp->boxMenu);

    if (JOY_NEW(PAD_KEY_UP)) {
        if (menu->selectedMenuItemIndex) {
            menu->selectedMenuItemIndex--;
            return BOX_MENU_NAVIGATION_UP_DOWN;
        } else if (menu->totalMenuItems >= 3) {
            menu->selectedMenuItemIndex = menu->totalMenuItems - 1;
            return BOX_MENU_NAVIGATION_UP_DOWN;
        }
    }

    if (JOY_NEW(PAD_KEY_DOWN)) {
        if (menu->selectedMenuItemIndex < (menu->totalMenuItems - 1)) {
            menu->selectedMenuItemIndex++;
            return BOX_MENU_NAVIGATION_UP_DOWN;
        } else if (menu->totalMenuItems >= 3) {
            menu->selectedMenuItemIndex = 0;
            return BOX_MENU_NAVIGATION_UP_DOWN;
        }
    }

    if (JOY_NEW(PAD_BUTTON_B)) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return BOX_MENU_NAVIGATION_B;
    }

    if (JOY_NEW(PAD_BUTTON_A)) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return menu->menuItems[menu->selectedMenuItemIndex];
    }

    return BOX_MENU_NAVIGATION_NONE;
}

enum BoxMenuItem BoxMenu_GetSelectedMenuItem(BoxApplication *boxApp)
{
    BoxMenu *menu = &(boxApp->boxMenu);
    return menu->menuItems[menu->selectedMenuItemIndex];
}

enum BoxMenuItem BoxMenu_GetDefaultMenuItem(BoxApplication *boxApp)
{
    BoxMenu *menu = &(boxApp->boxMenu);
    return menu->menuItems[0];
}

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

void BoxMenu_FillYesNo(BoxApplication *boxApp, u32 menuItemIndex)
{
    BoxMenu *menu = &boxApp->boxMenu;

    BoxMenu_ClearMenuItems(menu);
    BoxMenu_AddMenuItem(menu, BOX_MENU_YES);
    BoxMenu_AddMenuItem(menu, BOX_MENU_NO);

    menu->selectedMenuItemIndex = menuItemIndex;
    menu->unread_23 = 0;
}

void BoxMenu_FillTopLevelMenuItems(BoxApplication *boxApp)
{
    BoxMenu *menu = &(boxApp->boxMenu);

    BoxMenu_ClearMenuItems(menu);
    menu->unread_23 = 1;

    switch (BoxApp_GetBoxMode(boxApp)) {
    case PC_MODE_MOVE_MONS:
    default:
        if (BoxApp_GetPreviewMonSource(boxApp) == PREVIEW_MON_IN_CURSOR) {
            BoxMenu_AddMenuItem(menu, BoxApp_IsMonUnderCursor(boxApp) ? BOX_MENU_SHIFT : BOX_MENU_PLACE);
        } else {
            BoxMenu_AddMenuItem(menu, BOX_MENU_MOVE);
        }

        BoxMenu_AddMenuItem(menu, BOX_MENU_SUMMARY);

        const PCMonPreview *preview = BoxApp_GetPCMonPreview(boxApp);

        if (preview->isEgg == FALSE) {
            BoxMenu_AddMenuItem(menu, BOX_MENU_ITEM);
        }

        BoxMenu_AddMenuItem(menu, (BoxApp_GetCursorLocation(boxApp) == CURSOR_IN_BOX) ? BOX_MENU_WITHDRAW : BOX_MENU_STORE);
        BoxMenu_AddMenuItem(menu, BOX_MENU_MARK);
        BoxMenu_AddMenuItem(menu, BOX_MENU_RELEASE);
        BoxMenu_AddMenuItem(menu, BOX_MENU_CANCEL);
        break;
    case PC_MODE_DEPOSIT:
        BoxMenu_AddMenuItem(menu, BOX_MENU_STORE);
        BoxMenu_AddMenuItem(menu, BOX_MENU_SUMMARY);
        BoxMenu_AddMenuItem(menu, BOX_MENU_MARK);
        BoxMenu_AddMenuItem(menu, BOX_MENU_RELEASE);
        BoxMenu_AddMenuItem(menu, BOX_MENU_CANCEL);
        break;
    case PC_MODE_WITHDRAW:
        BoxMenu_AddMenuItem(menu, BOX_MENU_WITHDRAW);
        BoxMenu_AddMenuItem(menu, BOX_MENU_SUMMARY);
        BoxMenu_AddMenuItem(menu, BOX_MENU_MARK);
        BoxMenu_AddMenuItem(menu, BOX_MENU_RELEASE);
        BoxMenu_AddMenuItem(menu, BOX_MENU_CANCEL);
        break;
    case PC_MODE_COMPARE:
        BoxMenu_AddMenuItem(menu, (BoxApp_GetCompareMonSlot(boxApp) == 0) ? BOX_MENU_SET_ON_LEFT : BOX_MENU_SET_ON_RIGHT);
        BoxMenu_AddMenuItem(menu, (BoxApp_GetCursorLocation(boxApp) == CURSOR_IN_BOX) ? BOX_MENU_WITHDRAW : BOX_MENU_STORE);
        BoxMenu_AddMenuItem(menu, BOX_MENU_MARK);
        BoxMenu_AddMenuItem(menu, BOX_MENU_CANCEL);
    }
}

void BoxMenu_FillItemsMenu(BoxApplication *boxApp)
{
    BoxMenu *menu;
    u32 cursorItem, monItem;

    menu = &(boxApp->boxMenu);
    cursorItem = BoxApp_GetCursorItem(boxApp);
    monItem = BoxApp_GetPreviewedMonHeldItem(boxApp);

    BoxMenu_ClearMenuItems(menu);
    menu->unread_23 = 1;

    if (cursorItem != ITEM_NONE) {
        if (monItem != ITEM_NONE) {
            BoxMenu_AddMenuItem(menu, BOX_MENU_SWITCH);
        } else {
            BoxMenu_AddMenuItem(menu, BOX_MENU_GIVE);
        }

        BoxMenu_AddMenuItem(menu, BOX_MENU_BAG);
        BoxMenu_AddMenuItem(menu, BOX_MENU_INFO);
    } else {
        if (monItem != ITEM_NONE) {
            BoxMenu_AddMenuItem(menu, BOX_MENU_TAKE);
            BoxMenu_AddMenuItem(menu, BOX_MENU_BAG);
            BoxMenu_AddMenuItem(menu, BOX_MENU_INFO);
        } else {
            BoxMenu_AddMenuItem(menu, BOX_MENU_GIVE);
        }
    }

    BoxMenu_AddMenuItem(menu, BOX_MENU_ITEMS_CANCEL);
}

void BoxMenu_FillHeaderMenu(BoxApplication *boxApp)
{
    BoxMenu *menu = &(boxApp->boxMenu);
    const PCBoxes *pcBoxes = BoxApp_GetPCBoxes(boxApp);

    BoxMenu_ClearMenuItems(menu);
    BoxMenu_AddMenuItem(menu, BOX_MENU_JUMP);

    if (BoxApp_GetBoxMode(boxApp) != PC_MODE_COMPARE) {
        BoxMenu_AddMenuItem(menu, BOX_MENU_WALLPAPER);
        BoxMenu_AddMenuItem(menu, BOX_MENU_NAME);
    }

    BoxMenu_AddMenuItem(menu, BOX_MENU_HEADER_CANCEL);

    menu->unread_23 = 2;
}

void BoxMenu_FillWallpaperMenu(BoxApplication *boxApp, enum BoxMenuItem menuItem)
{
    BoxMenu *menu = &(boxApp->boxMenu);
    const PCBoxes *pcBoxes = BoxApp_GetPCBoxes(boxApp);
    u32 numUnlockedWallpapers;

    BoxMenu_ClearMenuItems(menu);
    BoxMenu_AddMenuItem(menu, BOX_MENU_SCENERY_1);
    BoxMenu_AddMenuItem(menu, BOX_MENU_SCENERY_2);
    BoxMenu_AddMenuItem(menu, BOX_MENU_SCENERY_3);
    BoxMenu_AddMenuItem(menu, BOX_MENU_ETCETERA);

    numUnlockedWallpapers = PCBoxes_CountUnlockedWallpapers(pcBoxes);

    if (numUnlockedWallpapers > 0) {
        BoxMenu_AddMenuItem(menu, BOX_MENU_FRIENDS_1);
    }

    if (numUnlockedWallpapers > MAX_WALLPAPERS_PER_PAGE) {
        BoxMenu_AddMenuItem(menu, BOX_MENU_FRIENDS_2);
    }

    menu->unread_23 = 3;

    if (menuItem >= BOX_MENU_FIRST_WALLPAPER_PAGE && menuItem <= BOX_MENU_LAST_WALLPAPER_PAGE) {
        menu->selectedMenuItemIndex = menuItem - BOX_MENU_FIRST_WALLPAPER_PAGE;
    } else {
        GF_ASSERT(FALSE);
    }
}

void BoxMenu_FillWallpaperSelectionMenu(BoxApplication *boxApp, enum BoxMenuItem menuItem);

void BoxMenu_FillMarkingsMenu(BoxApplication *boxApp);

void BoxMenu_ToggleMarking(BoxApplication *boxApp, u32 marking);

void BoxMenu_ClearMenuItems(BoxMenu *menu);

void BoxMenu_AddMenuItem(BoxMenu *menu, enum BoxMenuItem menuItem);

enum BoxMenuItem BoxMenu_GetMenuNavigation(BoxApplication *boxApp);

enum BoxMenuItem BoxMenu_GetSelectedMenuItem(BoxApplication *boxApp);

enum BoxMenuItem BoxMenu_GetDefaultMenuItem(BoxApplication *boxApp);

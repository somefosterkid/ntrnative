#include "applications/pc_boxes/menu.h"

#include <nitro.h>

#include "constants/items.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"

#include "pc_boxes.h"
#include "sound_playback.h"
#include "system.h"

static void BoxMenu_ClearMenuItems(BoxMenu *menu);
static void BoxMenu_AddMenuItem(BoxMenu *menu, enum BoxMenuItem menuItem);

void BoxMenu_FillYesNo(BoxApplication *boxApp, u32 menuItemIndex);

void BoxMenu_FillTopLevelMenuItems(BoxApplication *boxApp);

void BoxMenu_FillItemsMenu(BoxApplication *boxApp);

void BoxMenu_FillHeaderMenu(BoxApplication *boxApp);

void BoxMenu_FillWallpaperMenu(BoxApplication *boxApp, enum BoxMenuItem menuItem);

void BoxMenu_FillWallpaperSelectionMenu(BoxApplication *boxApp, enum BoxMenuItem menuItem)
{
    static const u16 sWallpaperPages[][MAX_WALLPAPERS_PER_PAGE] = {
        { BOX_MENU_FOREST, BOX_MENU_CITY, BOX_MENU_DESERT, BOX_MENU_SAVANNA },
        { BOX_MENU_CRAG, BOX_MENU_VOLCANO, BOX_MENU_SNOW, BOX_MENU_CAVE },
        { BOX_MENU_BEACH, BOX_MENU_SEAFLOOR, BOX_MENU_RIVER, BOX_MENU_SKY },
        { BOX_MENU_POKECENTER, BOX_MENU_MACHINE, BOX_MENU_CHECKS, BOX_MENU_SIMPLE },
    };
    BoxMenu *menu = &(boxApp->boxMenu);
    const PCBoxes *pcBoxes = BoxApp_GetPCBoxes(boxApp);
    int i;

    BoxMenu_ClearMenuItems(menu);

    if (menuItem >= BOX_MENU_FIRST_WALLPAPER_PAGE && menuItem <= BOX_MENU_LAST_DEFAULT_WALLPAPER_PAGE) {
        menuItem -= BOX_MENU_FIRST_WALLPAPER_PAGE;

        for (i = 0; i < MAX_WALLPAPERS_PER_PAGE; i++) {
            BoxMenu_AddMenuItem(menu, sWallpaperPages[menuItem][i]);
        }
    } else { // unlockable wallpapers
        int firstUnlockedWallpaperPageCount = 0;
        int addedWallpaperCount = 0;

        if (menuItem == BOX_MENU_FRIENDS_2) {
            firstUnlockedWallpaperPageCount = MAX_WALLPAPERS_PER_PAGE;
        }

        for (i = 0; i < MAX_UNLOCKABLE_WALLPAPERS; i++) {
            if (PCBoxes_CheckHasUnlockedWallpaper(pcBoxes, i)) {
                if (firstUnlockedWallpaperPageCount) {
                    firstUnlockedWallpaperPageCount--;
                } else {
                    BoxMenu_AddMenuItem(menu, BOX_MENU_FIRST_UNLOCKABLE_WALLPAPER + i);

                    if (++addedWallpaperCount >= MAX_WALLPAPERS_PER_PAGE) {
                        break;
                    }
                }
            }
        }
    }

    menu->unread_23 = 3;
}

void BoxMenu_FillMarkingsMenu(BoxApplication *boxApp);

void BoxMenu_ToggleMarking(BoxApplication *boxApp, u32 marking);

void BoxMenu_ClearMenuItems(BoxMenu *menu);

void BoxMenu_AddMenuItem(BoxMenu *menu, enum BoxMenuItem menuItem);

enum BoxMenuItem BoxMenu_GetMenuNavigation(BoxApplication *boxApp);

enum BoxMenuItem BoxMenu_GetSelectedMenuItem(BoxApplication *boxApp);

enum BoxMenuItem BoxMenu_GetDefaultMenuItem(BoxApplication *boxApp);

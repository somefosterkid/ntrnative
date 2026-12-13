#include "names/plat_applications_pc_boxes_menu_graphics__BoxMenuGraphics_LoadGraphics.h"
#include "error_handling.h"
#include "applications/pc_boxes/menu_graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/defs.h"

#include "bg_window.h"
#include "enums.h"
#include "graphics.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "render_window.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "res/text/bank/pokemon_storage_system.h"

static void DrawMessageBoxFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height);
static void BoxMenuGraphics_DrawMarking(BoxMenuGraphics *menuGraphics, Window *window, u8 markings, u32 markingID);
static void BoxMenuGraphics_PutMenuToTilemap(BoxMenuGraphics *menuGraphics, u32 totalMenuItems);
static void DrawMenuFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height);
static void ClearMenuFromTilemap(BgConfig *bgConfig, Window *window);
static void ClearMessageBoxFromTilemap(BgConfig *bgConfig, Window *window);

BOOL BoxMenuGraphics_Init(BoxMenuGraphics *menuGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused, MessageLoader *boxMessagesLoader, const StringTemplate *messageVariableBuffer, int optionsFrame);

void BoxMenuGraphics_Free(BoxMenuGraphics *menuGraphics);

void BoxMenuGraphics_LoadGraphics(BoxMenuGraphics *menuGraphics);

void BoxMenuGraphics_ShowMessage(BoxMenuGraphics *menuGraphics, u32 boxMessageID);

void DrawMessageBoxFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height);

void BoxMenuGraphics_ShowMenu(BoxMenuGraphics *menuGraphics, const BoxMenu *menu);

void BoxMenuGraphics_DrawMarking(BoxMenuGraphics *menuGraphics, Window *window, u8 markings, u32 markingID);

void BoxMenuGraphics_PutMenuToTilemap(BoxMenuGraphics *menuGraphics, u32 totalMenuItems);

void BoxMenuGraphics_CloseMessageBox(BoxMenuGraphics *menuGraphics);

void BoxMenuGraphics_CloseMenu(BoxMenuGraphics *menuGraphics);

void BoxMenuGraphics_DrawMenuCursor(BoxMenuGraphics *menuGraphics, const BoxMenu *menu);

void BoxMenuGraphics_UpdateMarkings(BoxMenuGraphics *menuGraphics, const BoxMenu *menu);

void DrawMenuFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height);

void ClearMenuFromTilemap(BgConfig *bgConfig, Window *window);

void ClearMessageBoxFromTilemap(BgConfig *bgConfig, Window *window);


/* D/P BoxMenuGraphics_Init: Platinum's, D/P loads the markings char data by NARC id (18 = graphic/box) and the menu bank from msgdata 26 bank 14 */
BOOL BoxMenuGraphics_Init(BoxMenuGraphics *menuGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused, MessageLoader *boxMessagesLoader, const StringTemplate *messageVariableBuffer, int optionsFrame)
{
    menuGraphics->unusedBoxGraphics = boxGraphics;
    menuGraphics->bgConfig = bgConfig;
    menuGraphics->unusedBoxApp = boxApp;
    menuGraphics->messageVariableBuffer = messageVariableBuffer;
    menuGraphics->optionsFrame = optionsFrame;
    menuGraphics->boxMessagesLoader = boxMessagesLoader;
    menuGraphics->menuItemsLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, 26, 14, HEAP_ID_BOX_GRAPHICS);
    menuGraphics->tempString = String_Init(64, HEAP_ID_BOX_GRAPHICS);
    menuGraphics->formattedString = String_Init(64, HEAP_ID_BOX_GRAPHICS);
    menuGraphics->isMessageBoxOpen = FALSE;
    menuGraphics->isMenuOpen = FALSE;
    menuGraphics->windows = NULL;
    menuGraphics->markingsCharDataBuffer = Graphics_GetCharData(18, 25, TRUE, &menuGraphics->markingsCharData, HEAP_ID_BOX_GRAPHICS);

    if (menuGraphics->markingsCharDataBuffer == NULL || menuGraphics->tempString == NULL || menuGraphics->formattedString == NULL) {
        return FALSE;
    }

    return TRUE;
}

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

void DrawMessageBoxFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height);
void BoxMenuGraphics_DrawMarking(BoxMenuGraphics *menuGraphics, Window *window, u8 markings, u32 markingID);
void BoxMenuGraphics_PutMenuToTilemap(BoxMenuGraphics *menuGraphics, u32 totalMenuItems);
void DrawMenuFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height);
void ClearMenuFromTilemap(BgConfig *bgConfig, Window *window);
void ClearMessageBoxFromTilemap(BgConfig *bgConfig, Window *window);

BOOL BoxMenuGraphics_Init(BoxMenuGraphics *menuGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused, MessageLoader *boxMessagesLoader, const StringTemplate *messageVariableBuffer, int optionsFrame);

void BoxMenuGraphics_Free(BoxMenuGraphics *menuGraphics)
{
    if (menuGraphics->windows != NULL) {
        for (int i = 0; i < MENU_GRAPHICS_WINDOW_COUNT; i++) {
            Window_Remove(&menuGraphics->windows[i]);
        }

        if (menuGraphics->markingsCharDataBuffer != NULL) {
            Heap_Free(menuGraphics->markingsCharDataBuffer);
        }

        if (menuGraphics->menuItemsLoader != NULL) {
            MessageLoader_Free(menuGraphics->menuItemsLoader);
        }

        if (menuGraphics->tempString != NULL) {
            String_Free(menuGraphics->tempString);
        }

        if (menuGraphics->formattedString != NULL) {
            String_Free(menuGraphics->formattedString);
        }

        Heap_Free(menuGraphics->windows);
        menuGraphics->windows = NULL;
    }
}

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

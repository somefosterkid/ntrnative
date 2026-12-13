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

void BoxMenuGraphics_Free(BoxMenuGraphics *menuGraphics);

void BoxMenuGraphics_LoadGraphics(BoxMenuGraphics *menuGraphics);

void BoxMenuGraphics_ShowMessage(BoxMenuGraphics *menuGraphics, u32 boxMessageID)
{
    Window_PutToTilemap(&menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE]);
    DrawMessageBoxFrame(menuGraphics->bgConfig, menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE].bgLayer, menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE].tilemapLeft, menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE].tilemapTop, menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE].width, menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE].height);
    Window_FillTilemap(&menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE], MENU_GRAPHICS_WINDOW_BG_COLOR);
    MessageLoader_GetString(menuGraphics->boxMessagesLoader, boxMessageID, menuGraphics->tempString);
    StringTemplate_Format(menuGraphics->messageVariableBuffer, menuGraphics->formattedString, menuGraphics->tempString);
    Text_AddPrinterWithParams(&menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE], FONT_MESSAGE, menuGraphics->formattedString, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    Window_LoadTiles(&menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE]);
    Bg_CopyTilemapBufferToVRAM(menuGraphics->bgConfig, BG_LAYER_MAIN_1);

    menuGraphics->isMessageBoxOpen = TRUE;
}

void DrawMessageBoxFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height)
{
    u16 *tilemap;
    u32 i;

    tilemap = Bg_GetTilemapBuffer(bgConfig, bgLayer);
    tilemap += ((tilemapTop - 1) * 32) + (tilemapLeft - 2);

    tilemap[0] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | MESSAGE_BOX_FRAME_TILE_BASE;
    tilemap[1] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 1);

    for (i = 0; i < width; i++) {
        tilemap[2 + i] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 2);
    }

    tilemap[2 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 3);
    tilemap[3 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 4);
    tilemap[4 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 5);

    tilemap += 32;

    for (i = 0; i < height; i++) {
        tilemap[0] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 6);
        tilemap[1] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 7);
        tilemap[2 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 9);
        tilemap[3 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 10);
        tilemap[4 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 11);
        tilemap += 32;
    }

    tilemap[0] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 12);
    tilemap[1] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 13);

    for (i = 0; i < width; i++) {
        tilemap[2 + i] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 14);
    }

    tilemap[2 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 15);
    tilemap[3 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 16);
    tilemap[4 + width] = TILEMAP_PALETTE_SHIFT(MESSAGE_BOX_FRAME_PLTT_SLOT) | (MESSAGE_BOX_FRAME_TILE_BASE + 17);
}

void BoxMenuGraphics_ShowMenu(BoxMenuGraphics *menuGraphics, const BoxMenu *menu)
{
    Window *window;
    u32 y, i;

    if (menuGraphics->isMenuOpen) {
        ClearMenuFromTilemap(menuGraphics->bgConfig, &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MENU]);
    }

    window = &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MENU];
    Window_FillTilemap(window, MENU_GRAPHICS_WINDOW_BG_COLOR);
    y = (MAX_MENU_ITEMS - menu->totalMenuItems) * MENU_ITEM_HEIGHT;

    for (i = 0; i < menu->totalMenuItems; i++) {
        if (menu->menuItems[i] >= BOX_MENU_FIRST_MARKING && menu->menuItems[i] <= BOX_MENU_LAST_MARKING) {
            BoxMenuGraphics_DrawMarking(menuGraphics, window, menu->markings, menu->menuItems[i] - BOX_MENU_FIRST_MARKING);
        } else {
            MessageLoader_GetString(menuGraphics->menuItemsLoader, PokemonStorageSystem_Text_Jump + menu->menuItems[i], menuGraphics->tempString);
            Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, menuGraphics->tempString, 10, y, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_MENU, NULL);
        }

        y += MENU_ITEM_HEIGHT;
    }

    BoxMenuGraphics_DrawMenuCursor(menuGraphics, menu);
    BoxMenuGraphics_PutMenuToTilemap(menuGraphics, menu->totalMenuItems);

    Window_LoadTiles(window);
    Bg_CopyTilemapBufferToVRAM(menuGraphics->bgConfig, BG_LAYER_MAIN_1);

    menuGraphics->isMenuOpen = TRUE;
}

void BoxMenuGraphics_DrawMarking(BoxMenuGraphics *menuGraphics, Window *window, u8 markings, u32 markingID)
{
    Window_BlitBitmapRectWithTransparency(window, menuGraphics->markingsCharData->pRawData, markingID * 8, ((markings & (1 << markingID)) ? 0 : 8), MAX_POKEMON_MARKINGS * 8, 16, 44, markingID * MENU_ITEM_HEIGHT + 4, 8, 8, 0xff);
}

void BoxMenuGraphics_PutMenuToTilemap(BoxMenuGraphics *menuGraphics, u32 totalMenuItems)
{
    u16 *tilemap;
    u32 x, y, tile, blankRows;

    tilemap = Bg_GetTilemapBuffer(menuGraphics->bgConfig, BG_LAYER_MAIN_1);
    tilemap += MENU_WINDOW_TILEMAP_TOP * 32 + MENU_WINDOW_TILEMAP_LEFT;
    tile = MENU_WINDOW_BASE_TILE;
    blankRows = MAX_MENU_ITEMS - totalMenuItems;
    tilemap += blankRows * MENU_ITEM_TILE_ROWS * 32;
    tile += blankRows * MENU_ITEM_TILE_ROWS * MENU_WINDOW_WIDTH;

    for (y = 0; y < totalMenuItems * MENU_ITEM_TILE_ROWS; y++) {
        for (x = 0; x < MENU_WINDOW_WIDTH; x++) {
            tilemap[x] = (MENU_WINDOW_PLTT_SLOT << 12) | tile;
            tile++;
        }

        tilemap += 32;
    }

    DrawMenuFrame(menuGraphics->bgConfig, BG_LAYER_MAIN_1, MENU_WINDOW_TILEMAP_LEFT, MENU_WINDOW_TILEMAP_TOP + blankRows * MENU_ITEM_TILE_ROWS, MENU_WINDOW_WIDTH, totalMenuItems * MENU_ITEM_TILE_ROWS);
}

void BoxMenuGraphics_CloseMessageBox(BoxMenuGraphics *menuGraphics)
{
    if (menuGraphics->isMessageBoxOpen) {
        ClearMessageBoxFromTilemap(menuGraphics->bgConfig, &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MESSAGE]);
        menuGraphics->isMessageBoxOpen = FALSE;
    }

    if (menuGraphics->isMenuOpen) {
        ClearMenuFromTilemap(menuGraphics->bgConfig, &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MENU]);
        menuGraphics->isMenuOpen = FALSE;
    }

    Bg_CopyTilemapBufferToVRAM(menuGraphics->bgConfig, BG_LAYER_MAIN_1);
}

void BoxMenuGraphics_CloseMenu(BoxMenuGraphics *menuGraphics)
{
    if (menuGraphics->isMenuOpen) {
        ClearMenuFromTilemap(menuGraphics->bgConfig, &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MENU]);
        menuGraphics->isMenuOpen = FALSE;
    }

    Bg_CopyTilemapBufferToVRAM(menuGraphics->bgConfig, BG_LAYER_MAIN_1);
}

void BoxMenuGraphics_DrawMenuCursor(BoxMenuGraphics *menuGraphics, const BoxMenu *menu)
{
    Window *menuWindow = &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MENU];
    u32 y = (MAX_MENU_ITEMS - menu->totalMenuItems) * MENU_ITEM_HEIGHT;

    Window_FillRectWithColor(menuWindow, MENU_GRAPHICS_WINDOW_BG_COLOR, 0, y, 10, menu->totalMenuItems * MENU_ITEM_HEIGHT);
    Window_DrawMenuCursor(menuWindow, 0, y + (menu->selectedMenuItemIndex * MENU_ITEM_HEIGHT));
    Window_LoadTiles(menuWindow);
}

void BoxMenuGraphics_UpdateMarkings(BoxMenuGraphics *menuGraphics, const BoxMenu *menu)
{
    Window *window = &menuGraphics->windows[MENU_GRAPHICS_WINDOW_MENU];

    for (int i = 0; i < 6; i++) {
        BoxMenuGraphics_DrawMarking(menuGraphics, window, menu->markings, i);
    }

    Window_LoadTiles(window);
}

void DrawMenuFrame(BgConfig *bgConfig, u32 bgLayer, u32 tilemapLeft, u32 tilemapTop, u32 width, u32 height)
{
    u16 *tilemap;
    u32 i;

    tilemap = Bg_GetTilemapBuffer(bgConfig, bgLayer);
    tilemap += ((tilemapTop - 1) * 32) + (tilemapLeft - 1);
    *tilemap = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | MENU_FRAME_TILE_BASE;

    for (i = 0; i < width; i++) {
        tilemap[i + 1] = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 1);
    }

    tilemap[width + 1] = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 2);
    tilemap += 32;

    for (i = 0; i < height; i++) {
        *tilemap = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 3);
        tilemap[width + 1] = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 5);
        tilemap += 32;
    }

    *tilemap = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 6);

    for (i = 0; i < width; i++) {
        tilemap[i + 1] = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 7);
    }

    tilemap[width + 1] = TILEMAP_PALETTE_SHIFT(MENU_FRAME_PLTT_SLOT) | (MENU_FRAME_TILE_BASE + 8);
}

void ClearMenuFromTilemap(BgConfig *bgConfig, Window *window)
{
    u16 *tilemap;
    u32 x, y;

    tilemap = Bg_GetTilemapBuffer(bgConfig, window->bgLayer);
    tilemap += ((window->tilemapTop - 1) * 32) + (window->tilemapLeft - 1);

    for (y = 0; y < (window->height + 2); y++) {
        for (x = 0; x < (window->width + 2); x++) {
            tilemap[x] = 0;
        }

        tilemap += 32;
    }
}

void ClearMessageBoxFromTilemap(BgConfig *bgConfig, Window *window)
{
    u16 *tilemap;
    u32 x, y;

    tilemap = Bg_GetTilemapBuffer(bgConfig, window->bgLayer);
    tilemap += ((window->tilemapTop - 1) * 32) + (window->tilemapLeft - 2);

    for (y = 0; y < (window->height + 2); y++) {
        for (x = 0; x < (window->width + 5); x++) {
            tilemap[x] = 0;
        }

        tilemap += 32;
    }
}

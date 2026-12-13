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

void BoxMenuGraphics_LoadGraphics(BoxMenuGraphics *menuGraphics)
{
    static const WindowTemplate windowTemplate[MENU_GRAPHICS_WINDOW_COUNT] = {
        [MENU_GRAPHICS_WINDOW_MESSAGE] = {
            .bgLayer = BG_LAYER_MAIN_1,
            .tilemapLeft = 2,
            .tilemapTop = 21,
            .width = 27,
            .height = 2,
            .palette = 4,
            .baseTile = 539,
        },
        [MENU_GRAPHICS_WINDOW_MENU] = {
            .bgLayer = BG_LAYER_MAIN_1,
            .tilemapLeft = MENU_WINDOW_TILEMAP_LEFT,
            .tilemapTop = MENU_WINDOW_TILEMAP_TOP,
            .width = MENU_WINDOW_WIDTH,
            .height = MENU_WINDOW_HEIGHT,
            .palette = MENU_WINDOW_PLTT_SLOT,
            .baseTile = MENU_WINDOW_BASE_TILE,
        },
    };

    menuGraphics->windows = Window_New(HEAP_ID_BOX_GRAPHICS, MENU_GRAPHICS_WINDOW_COUNT);

    if (menuGraphics->windows != NULL) {
        for (int i = 0; i < MENU_GRAPHICS_WINDOW_COUNT; i++) {
            Window_AddFromTemplate(menuGraphics->bgConfig, &menuGraphics->windows[i], &windowTemplate[i]);
        }
    }

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PL_WINFRAME, 0, menuGraphics->bgConfig, BG_LAYER_MAIN_1, MENU_FRAME_TILE_BASE, 0, 0, HEAP_ID_BOX_GRAPHICS);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_WINFRAME, 24, 0, PLTT_OFFSET(MENU_FRAME_PLTT_SLOT), PALETTE_SIZE_BYTES, HEAP_ID_BOX_GRAPHICS);
    LoadMessageBoxGraphics(menuGraphics->bgConfig, BG_LAYER_MAIN_1, MESSAGE_BOX_FRAME_TILE_BASE, MESSAGE_BOX_FRAME_PLTT_SLOT, menuGraphics->optionsFrame, HEAP_ID_BOX_GRAPHICS);
}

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

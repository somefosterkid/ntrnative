#include "overlay005/map_name_popup.h"

#include <nitro.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "map_header.h"
#include "map_header_util.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#define POPUP_WIDTH_TILES  17
#define POPUP_HEIGHT_TILES 5
#define POPUP_SIZE_TILES   (POPUP_WIDTH_TILES * POPUP_HEIGHT_TILES)

enum MapNamePopUpState {
    MAP_NAME_POPUP_STATE_END,
    MAP_NAME_POPUP_STATE_SLIDE_IN,
    MAP_NAME_POPUP_STATE_SLIDE_OUT,
    MAP_NAME_POPUP_STATE_WAIT
};

void MapNamePopUp_CreateWindow(MapNamePopUp *mapPopUp);
void MapNamePopUp_LoadAreaGfx(MapNamePopUp *mapPopUp, u8 bgLayer, u16 tileStart, u8 plttOffset, u8 unused);
void MapNamePopUp_Reset(MapNamePopUp *mapPopUp);
void MapNamePopUp_SetBgConfig(MapNamePopUp *mapPopUp, BgConfig *bgConfig);
void SysTask_MapNamePopUpWindow(SysTask *task, void *data);
void MapNamePopUp_DrawWindowFrame(MapNamePopUp *mapPopUp, s32 strWidth);
void MapNamePopUp_StartSlideOut(MapNamePopUp *mapPopUp);
void MapNamePopUp_PrintMapName(MapNamePopUp *mapPopUp, const String *string);
void MapNamePopUp_LoadPalette(void *src, u16 size, u16 offset);

extern const char ov05_021FD610[];
extern const char ov05_021FD62C[];

NNSG2dCharacterData *LoadCharacterDataFromFile(void **char_ret, enum HeapID heapID, const char *path);
NNSG2dPaletteData *LoadPaletteDataFromFile(void **pltt_ret, enum HeapID heapID, const char *path);

void MapNamePopUp_CreateWindow(MapNamePopUp *mapPopUp)
{
    Window_Add(mapPopUp->bgConfig, &mapPopUp->window, BG_LAYER_MAIN_3, 0, 0, 32, 3, 7, 0x2CD);
    MapNamePopUp_LoadAreaGfx(mapPopUp, BG_LAYER_MAIN_3, 0x3CF, 7, 0);
}

void MapNamePopUp_LoadAreaGfx(MapNamePopUp *mapPopUp, u8 bgLayer, u16 tileStart, u8 plttOffset, u8 unused)
{
    NNSG2dPaletteData *paletteData;
    void *ptr;

    mapPopUp->charData = LoadCharacterDataFromFile(&mapPopUp->tiles, HEAP_ID_FIELD1, ov05_021FD610);
    Bg_LoadTiles(mapPopUp->bgConfig, bgLayer, mapPopUp->charData->pRawData, mapPopUp->charData->szByte, tileStart);
    paletteData = LoadPaletteDataFromFile(&ptr, HEAP_ID_FIELD1, ov05_021FD62C);
    MapNamePopUp_LoadPalette(paletteData->pRawData, 1, plttOffset);
    Heap_Free(ptr);
}

void MapNamePopUp_DrawWindowFrame(MapNamePopUp *mapPopUp, s32 strWidth)
{
    int marginSize = ((strWidth + 8) / 8 * 8) - strWidth;
    int leftMargin = marginSize / 2;
    u8 spareTile;
    int strWidthTiles;
    int xOffset;
    int width;
    u8 i;

    if (8 <= (4 + leftMargin)) {
        spareTile = 0;
    } else {
        spareTile = (((8 - (4 + leftMargin)) * 2) + 8 - 1) / 8;
    }

    width = strWidth;

    if (width <= 0) {
        strWidthTiles = 0;
        xOffset = 0;
    } else {
        strWidthTiles = ((width + 8) / 8) + spareTile;
        xOffset = ((strWidthTiles * 8) + 8 - strWidth) / 2;
    }

    mapPopUp->xOffset = (8 - 4) + xOffset;
    Window_FillTilemap(&mapPopUp->window, 0);

    Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 8, 0, 8, 8, 0, 0, 8, 8);
    Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 24, 0, 8, 8, (strWidthTiles + 1) * 8, 0, 8, 8);
    Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 56, 0, 8, 8, 0, 8, 8, 8);
    Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 64, 0, 8, 8, (strWidthTiles + 1) * 8, 8, 8, 8);
    Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 32, 0, 8, 8, 0, 16, 8, 8);
    Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 48, 0, 8, 8, (strWidthTiles + 1) * 8, 16, 8, 8);

    for (i = 0; i < strWidthTiles; i++) {
        Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 16, 0, 8, 8, (i + 1) * 8, 0, 8, 8);
        Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 72, 0, 8, 8, (i + 1) * 8, 8, 8, 8);
        Window_BlitBitmapRect(&mapPopUp->window, mapPopUp->charData->pRawData, 40, 0, 8, 8, (i + 1) * 8, 16, 8, 8);
    }

    Window_CopyToVRAM(&mapPopUp->window);
}

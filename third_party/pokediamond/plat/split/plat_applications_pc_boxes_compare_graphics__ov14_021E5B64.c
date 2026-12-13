#include "applications/pc_boxes/compare_graphics.h"

#include <nitro.h>
#include <string.h>

#include "generated/pokemon_contest_types.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"

#include "bg_window.h"
#include "coordinates.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/text/bank/box_messages.h"

static void BoxCompareGraphics_DrawSlotHighlight(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ShowPageLayer(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);
static void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_HideContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_CreateMovesWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveMovesWindows(BoxCompareGraphics *compareGraphics);
static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string);
static void BoxCompareGraphics_DrawLabels(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ClearLabels(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawBattleStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_DrawMoves(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset);
static void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);

BOOL BoxCompareGraphics_Init(BoxCompareGraphics **outCompareGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList, MessageLoader *msgLoader);

void BoxCompareGraphics_Free(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_LoadGraphics(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateSlotTabs(BoxCompareGraphics *compareGraphics, BOOL isSwitching);

void BoxCompareGraphics_RefreshSelectedSlot(BoxCompareGraphics *compareGraphics);

BOOL BoxCompareGraphics_ReturnTrue(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_StartPageChange(BoxCompareGraphics *compareGraphics);

BOOL BoxCompareGraphics_IsPageChangeDone(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawSlotHighlight(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ShowPageLayer(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);

void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_HideContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CreateMovesWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveMovesWindows(BoxCompareGraphics *compareGraphics);

static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string)
{
    return (window->width * TILE_WIDTH_PIXELS - Font_CalcStringWidth(font, string, 0)) / 2;
}

void BoxCompareGraphics_DrawLabels(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ClearLabels(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawBattleStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_DrawMoves(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset)
{
    static const CoordinatesS16 tabPositions[] = {
        { 112, 394 },
        { 144, 394 },
    };
    NNSG2dImageProxy imageProxy;
    SpriteResourcesHeader srHeader;

    SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, BoxGraphics_GetImagePaletteProxy(compareGraphics->boxGraphics), MonIconHelper_GetIconCellBank(compareGraphics->monIconHelper), MonIconHelper_GetIconAnimBank(compareGraphics->monIconHelper), 1);

    for (int i = 0; i < NUM_COMPARE_SLOTS; i++) {
        compareGraphics->monIconVramOffsets[i] = vramOffset + i * MON_ICON_TILE_DATA_SIZE;
        NNS_G2dInitImageProxy(&imageProxy);
        NNS_G2dSetImageLocation(&imageProxy, NNS_G2D_VRAM_TYPE_2DSUB, compareGraphics->monIconVramOffsets[i]);
        imageProxy.attr.mappingType = GXS_GetOBJVRamModeChar();
        compareGraphics->monIconSprites[i] = BoxGraphics_CreateSprite(compareGraphics->spriteList, &srHeader, tabPositions[i].x, tabPositions[i].y, 1 - i, NNS_G2D_VRAM_TYPE_2DSUB);
        Sprite_SetDrawFlag(compareGraphics->monIconSprites[i], FALSE);
    }
}

void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);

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
static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string);
void BoxCompareGraphics_DrawLabels(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_ClearLabels(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_DrawBattleStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_DrawMoves(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset);
void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);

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

void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset);

void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics)
{
    if (compareGraphics->compareButtonTask != NULL) {
        SysTask_Done(compareGraphics->compareButtonTask);
    }

    for (int i = 0; i < NUM_COMPARE_SLOTS; i++) {
        Sprite_Delete(compareGraphics->monIconSprites[i]);
        Sprite_Delete(compareGraphics->slotTabSprites[i]);

        for (int j = 0; j < CONTEST_TYPE_MAX; j++) {
            Sprite_Delete(compareGraphics->contestStatSprites[i][j]);
        }
    }

    Sprite_Delete(compareGraphics->compareButtonSprite);
    Heap_Free(compareGraphics->cellBankBuffer);
    Heap_Free(compareGraphics->animBankBuffer);
}

void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics)
{
    int compareMonSlot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp);
    const PCCompareMon *compareMon = BoxApp_GetCompareMonFrom(compareGraphics->boxApp, compareMonSlot);
    Sprite *sprite = compareGraphics->monIconSprites[compareMonSlot];
    BoxPokemon *boxMon = compareMon->mon;
    NNSG2dCharacterData *charData;

    if (BoxApp_IsMonUnderCursor(compareGraphics->boxApp)) {
        u32 palette = 4 + PokeIconPaletteIndex(compareMon->species, compareMon->form, compareMon->isEgg);

        MonIconHelper_ReadIconData(compareGraphics->monIconHelper, compareGraphics->iconCharBuffer, BoxPokemon_IconSpriteIndex(boxMon), sizeof(compareGraphics->iconCharBuffer));

        NNS_G2dGetUnpackedCharacterData(compareGraphics->iconCharBuffer, &charData);
        DC_FlushRange(charData->pRawData, MON_ICON_TILE_DATA_SIZE);
        GXS_LoadOBJ(charData->pRawData, compareGraphics->monIconVramOffsets[compareMonSlot], MON_ICON_TILE_DATA_SIZE);

        Sprite_SetExplicitPalette(sprite, palette);
        Sprite_SetDrawFlag(sprite, TRUE);
    } else {
        Sprite_SetDrawFlag(sprite, FALSE);
    }
}

void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot)
{
    Window *window;

    compareMonSlot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp);
    window = &compareGraphics->windows[COMPARE_WINDOW_SLOT_0_NAME + compareMonSlot];

    Window_FillTilemap(window, 0);

    if (BoxApp_IsMonUnderCursor(compareGraphics->boxApp)) {
        const PCCompareMon *compareMon = BoxApp_GetCompareMonFrom(compareGraphics->boxApp, compareMonSlot);
        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, compareMon->monName, GetCenteredTextX(window, 0, compareMon->monName), 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_COMPARE, NULL);
    }

    Window_LoadTiles(window);
}

void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param)
{
    BoxCompareGraphics *compareGraphics = param;
    BOOL pressedAnimation = BoxApp_IsCompareButtonPressed(compareGraphics->boxApp);

    if (Sprite_GetActiveAnim(compareGraphics->compareButtonSprite) == 3) {
        if (pressedAnimation) {
            Sprite_SetAnim(compareGraphics->compareButtonSprite, 4);
        }
    } else {
        if (pressedAnimation == FALSE) {
            Sprite_SetAnim(compareGraphics->compareButtonSprite, 3);
        }
    }
}

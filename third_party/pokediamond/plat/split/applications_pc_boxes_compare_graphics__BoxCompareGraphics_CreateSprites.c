#include "names/plat_applications_pc_boxes_compare_graphics__ov14_021E50EC.h"
#include "error_handling.h"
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
inline u32 GetCenteredTextX(Window *window, u32 font, const String *string);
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

void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);


/* D/P BoxCompareGraphics_CreateSprites: Platinum BoxCompareGraphics_CreateSprites; D/P loads by NARC id (18 = graphic/box), no open NARC handle */
void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics)
{
    static const CoordinatesS16 tabPositions[] = {
        { 0, 568 },
        { 256, 568 },
    };
    NNSG2dImageProxy imageProxy;
    SpriteResourcesHeader srHeader;
    u32 tilesSize, slot, i;

    compareGraphics->cellBankBuffer = Graphics_GetCellBank(18, 111, TRUE, &compareGraphics->cellBank, HEAP_ID_BOX_GRAPHICS);
    compareGraphics->animBankBuffer = Graphics_GetAnimBank(18, 112, TRUE, &compareGraphics->animBank, HEAP_ID_BOX_GRAPHICS);

    Graphics_LoadPalette(18, 113, PAL_LOAD_SUB_OBJ, 0, 3 * PALETTE_SIZE_BYTES, HEAP_ID_BOX_GRAPHICS);
    NNS_G2dInitImageProxy(&imageProxy);
    tilesSize = Graphics_LoadImageMapping(18, 110, TRUE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DSUB, 0, HEAP_ID_BOX_GRAPHICS, &imageProxy);
    SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, BoxGraphics_GetImagePaletteProxy(compareGraphics->boxGraphics), compareGraphics->cellBank, compareGraphics->animBank, 1);

    for (slot = 0; slot < NUM_COMPARE_SLOTS; slot++) {
        compareGraphics->slotTabSprites[slot] = BoxGraphics_CreateSprite(compareGraphics->spriteList, &srHeader, tabPositions[slot].x, tabPositions[slot].y, 0, NNS_G2D_VRAM_TYPE_2DSUB);

        Sprite_SetExplicitPalette(compareGraphics->slotTabSprites[slot], slot);
        Sprite_SetAnim(compareGraphics->slotTabSprites[slot], 0);

        for (i = 0; i < CONTEST_TYPE_MAX; i++) {
            compareGraphics->contestStatSprites[slot][i] = BoxGraphics_CreateSprite(compareGraphics->spriteList, &srHeader, 0, 0, 0, NNS_G2D_VRAM_TYPE_2DSUB);
            Sprite_SetAnim(compareGraphics->contestStatSprites[slot][i], 5 + slot);
            Sprite_SetExplicitPalette(compareGraphics->contestStatSprites[slot][i], slot);
            Sprite_SetDrawFlag(compareGraphics->contestStatSprites[slot][i], FALSE);
        }
    }

    Sprite_SetFlipMode(compareGraphics->slotTabSprites[1], NNS_G2D_RENDERERFLIP_H);
    compareGraphics->compareButtonSprite = BoxGraphics_CreateSprite(compareGraphics->spriteList, &srHeader, 128, 176 + 384, 0, NNS_G2D_VRAM_TYPE_2DSUB);
    Sprite_SetAnim(compareGraphics->compareButtonSprite, 3);
    Sprite_SetExplicitPalette(compareGraphics->compareButtonSprite, 2);
    compareGraphics->compareButtonTask = SysTask_Start(BoxCompareGraphics_CompareButtonTask, compareGraphics, 1);

    BoxCompareGraphics_CreateMonIconSprites(compareGraphics, tilesSize);
}

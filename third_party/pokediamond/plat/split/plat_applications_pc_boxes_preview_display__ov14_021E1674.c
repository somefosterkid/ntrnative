#include "applications/pc_boxes/preview_display.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"

#include "bg_window.h"
#include "font_special_chars.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "type_icon.h"

typedef struct RotationTaskState {
    u16 step;
    u16 page;
    u16 displayTicks;
    u16 scrollOffset;
    PCMonPreviewDisplay *previewDisplay;
} RotationTaskState;

void PCMonPreviewDisplay_CreateInfoSprites(PCMonPreviewDisplay *previewDisplay);
void PCMonPreviewDisplay_StartRotation(PCMonPreviewDisplay *previewDisplay);
void PCMonPreviewDisplay_StopRotation(PCMonPreviewDisplay *previewDisplay);
void PCMonPreviewDisplay_ResetRotation(PCMonPreviewDisplay *previewDisplay);
void PCMonPreviewDisplay_FreezeRotation(PCMonPreviewDisplay *previewDisplay);
void PCMonPreviewDisplay_RotationTask(SysTask *unused, void *param);
void PCMonPreviewDisplay_ScrollTypeIcons(PCMonPreviewDisplay *previewDisplay, fx32 scrollY);
void PCMonPreviewDisplay_HideTypeIcons(PCMonPreviewDisplay *previewDisplay);
void RotationTaskState_DrawScrollPages(RotationTaskState *rtState);
void PCMonPreviewDisplay_DrawRotationPage(Window *window, PCMonPreviewDisplay *previewDisplay, u32 page, u32 row);
void PCMonPreviewDisplay_DrawMonInfo(PCMonPreviewDisplay *previewDisplay);
void PCMonPreviewDisplay_DrawMarkings(PCMonPreviewDisplay *previewDisplay, u8 markings);

BOOL PCMonPreviewDisplay_Init(PCMonPreviewDisplay *previewDisplay, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList, const MessageLoader *msgLoader);

void PCMonPreviewDisplay_Free(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_UpdateAnimation(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_CreatePlaceholderSprite(PCMonPreviewDisplay *previewDisplay);

BOOL PCMonPreviewDisplay_IsPlaceholderSpriteDeleted(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_LoadGraphics(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_CreateInfoSprites(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_StartRotation(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_StopRotation(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_ResetRotation(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_FreezeRotation(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_RotationTask(SysTask *unused, void *param);

void PCMonPreviewDisplay_ScrollTypeIcons(PCMonPreviewDisplay *previewDisplay, fx32 scrollY);

void PCMonPreviewDisplay_HideTypeIcons(PCMonPreviewDisplay *previewDisplay);

void RotationTaskState_DrawScrollPages(RotationTaskState *rtState);

void PCMonPreviewDisplay_DrawRotationPage(Window *window, PCMonPreviewDisplay *previewDisplay, u32 page, u32 row);

void PCMonPreviewDisplay_ShowInitial(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_Refresh(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_Clear(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_DrawMonInfo(PCMonPreviewDisplay *previewDisplay);

BOOL PCMonPreviewDisplay_IsRefreshDone(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->isActive == FALSE) {
        return TRUE;
    }

    return TRUE;
}

void PCMonPreviewDisplay_UpdateMarkings(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->isActive == FALSE) {
        return;
    }

    if (BoxApp_IsMonAvailableToCursor(previewDisplay->boxApp)) {
        const PCMonPreview *preview;

        preview = BoxApp_GetPCMonPreview(previewDisplay->boxApp);
        PCMonPreviewDisplay_DrawMarkings(previewDisplay, preview->markings);
    }
}

void PCMonPreviewDisplay_DrawMarkings(PCMonPreviewDisplay *previewDisplay, u8 markings)
{
    u16 *markingsTiles;
    u32 tilemapOffset;

    tilemapOffset = (19 * 32) + 4;
    markingsTiles = Bg_GetTilemapBuffer(previewDisplay->bgConfig, 2);
    markingsTiles += tilemapOffset;

    for (int i = 0; i < 6; i++) {
        if (markings & (1 << i)) {
            markingsTiles[i] = (2 << 12) | (152 + i);
        } else {
            markingsTiles[i] = (2 << 12) | (132 + i);
        }
    }

    Bg_CopyTilemapBufferRangeToVRAM(previewDisplay->bgConfig, 2, markingsTiles, 6 * sizeof(u16), tilemapOffset);
}

void PCMonPreviewDisplay_UpdateHeldItem(PCMonPreviewDisplay *previewDisplay)
{
    const PCMonPreview *preview;

    if (previewDisplay->isActive == FALSE) {
        return;
    }

    preview = BoxApp_GetPCMonPreview(previewDisplay->boxApp);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_INFO], 0);

    if (preview->isEgg == FALSE) {
        Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_INFO], FONT_SYSTEM, preview->heldItemName, 0, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_INFO, NULL);
    }

    PCMonPreviewDisplay_ResetRotation(previewDisplay);
}

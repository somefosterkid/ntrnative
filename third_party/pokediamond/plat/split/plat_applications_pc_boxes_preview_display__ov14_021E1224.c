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

void PCMonPreviewDisplay_ScrollTypeIcons(PCMonPreviewDisplay *previewDisplay, fx32 scrollY)
{
    VecFx32 pos;

    for (int i = 0; i < MAX_TYPES; i++) {
        pos = *Sprite_GetPosition(previewDisplay->typeIconSprites[i]);
        pos.y -= scrollY;

        Sprite_SetPosition(previewDisplay->typeIconSprites[i], &pos);

        if ((i == 0) && Sprite_GetDrawFlag(previewDisplay->typeIconSprites[i])) {
            u32 unused1, unused2;

            unused1 = pos.x >> FX32_SHIFT;
            unused2 = pos.y >> FX32_SHIFT;
        }
    }
}

void PCMonPreviewDisplay_HideTypeIcons(PCMonPreviewDisplay *previewDisplay)
{
    for (int i = 0; i < 2; i++) {
        Sprite_SetDrawFlag(previewDisplay->typeIconSprites[i], FALSE);
    }
}

void RotationTaskState_DrawScrollPages(RotationTaskState *rtState)
{
    u32 nextPage;
    Window *window = &(rtState->previewDisplay->windows[PREVIEW_WINDOW_INFO]);

    Window_FillTilemap(window, 0);
    PCMonPreviewDisplay_DrawRotationPage(window, rtState->previewDisplay, rtState->page, 0);

    nextPage = rtState->page + 1;

    if (nextPage >= ROTATION_PAGE_COUNT) {
        nextPage = 0;
    }

    PCMonPreviewDisplay_DrawRotationPage(window, rtState->previewDisplay, nextPage, 1);
}

void PCMonPreviewDisplay_DrawRotationPage(Window *window, PCMonPreviewDisplay *previewDisplay, u32 page, u32 row)
{
    const String *str;
    u32 yOffset = (row * 16) + 0;

    switch (page) {
    case ROTATION_PAGE_HELD_ITEM:
        str = previewDisplay->boxApp->pcMonPreview.heldItemName;
        break;
    case ROTATION_PAGE_NATURE:
        str = previewDisplay->boxApp->pcMonPreview.nature;
        break;
    case ROTATION_PAGE_ABILITY:
        str = previewDisplay->boxApp->pcMonPreview.ability;
        break;

    case ROTATION_PAGE_TYPES:
        VecFx32 pos;
        u32 unused2, unused3;

        unused2 = TypeIcon_GetNARC();
        unused3 = TypeIcon_GetChar(previewDisplay->boxApp->pcMonPreview.type1);

        Graphics_LoadObjectTiles(TypeIcon_GetNARC(), TypeIcon_GetChar(previewDisplay->boxApp->pcMonPreview.type1), 0, 1504 * 0x20, 0, 1, HEAP_ID_BOX_GRAPHICS);

        pos = *Sprite_GetPosition(previewDisplay->typeIconSprites[0]);
        pos.y = (176 + (16 * row)) << FX32_SHIFT;

        Sprite_SetPosition(previewDisplay->typeIconSprites[0], &pos);
        Sprite_SetExplicitPalette(previewDisplay->typeIconSprites[0], 10 + TypeIcon_GetPltt(previewDisplay->boxApp->pcMonPreview.type1));
        Sprite_SetDrawFlag(previewDisplay->typeIconSprites[0], TRUE);

        if (previewDisplay->boxApp->pcMonPreview.type1 != previewDisplay->boxApp->pcMonPreview.type2) {
            Graphics_LoadObjectTiles(TypeIcon_GetNARC(), TypeIcon_GetChar(previewDisplay->boxApp->pcMonPreview.type2), 0, (1504 + 8) * 0x20, 0, 1, HEAP_ID_BOX_GRAPHICS);

            pos.x += (36 << FX32_SHIFT);

            Sprite_SetPosition(previewDisplay->typeIconSprites[1], &pos);
            Sprite_SetExplicitPalette(previewDisplay->typeIconSprites[1], 10 + TypeIcon_GetPltt(previewDisplay->boxApp->pcMonPreview.type2));
            Sprite_SetDrawFlag(previewDisplay->typeIconSprites[1], TRUE);
        } else {
            Sprite_SetDrawFlag(previewDisplay->typeIconSprites[1], FALSE);
        }
        return;
    default:
        return;
    }

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, str, 0, yOffset, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_INFO, NULL);
}

void PCMonPreviewDisplay_ShowInitial(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->isActive == FALSE) {
        return;
    }

    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_INFO], 0);

    if (BoxApp_IsMonAvailableToCursor(previewDisplay->boxApp)) {
        PCMonPreviewDisplay_DrawMonInfo(previewDisplay);
    }

    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_INFO]);
}

void PCMonPreviewDisplay_Refresh(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->isActive == FALSE) {
        return;
    }

    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_INFO], 0);

    if (previewDisplay->monSprite) {
        PokemonSprite_Delete(previewDisplay->monSprite);
        previewDisplay->monSprite = NULL;
    }

    if (BoxApp_IsMonAvailableToCursor(previewDisplay->boxApp)) {
        PCMonPreviewDisplay_DrawMonInfo(previewDisplay);
    } else {
        PCMonPreviewDisplay_DrawMarkings(previewDisplay, 0);
    }

    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_INFO]);

    PCMonPreviewDisplay_ResetRotation(previewDisplay);
}

void PCMonPreviewDisplay_Clear(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->isActive == FALSE) {
        return;
    }

    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], 15);
    Window_FillTilemap(&previewDisplay->windows[PREVIEW_WINDOW_INFO], 0);

    if (previewDisplay->monSprite) {
        PokemonSprite_Delete(previewDisplay->monSprite);
        previewDisplay->monSprite = NULL;
    }

    PCMonPreviewDisplay_DrawMarkings(previewDisplay, 0);

    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME]);
    Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_INFO]);

    PCMonPreviewDisplay_FreezeRotation(previewDisplay);
}

void PCMonPreviewDisplay_DrawMonInfo(PCMonPreviewDisplay *previewDisplay);

BOOL PCMonPreviewDisplay_IsRefreshDone(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_UpdateMarkings(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_DrawMarkings(PCMonPreviewDisplay *previewDisplay, u8 markings);

void PCMonPreviewDisplay_UpdateHeldItem(PCMonPreviewDisplay *previewDisplay);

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

void PCMonPreviewDisplay_Free(PCMonPreviewDisplay *previewDisplay)
{
    int i;

    // if not active, skip the wipe
    if (previewDisplay->isActive == FALSE) {
        return;
    }

    if (previewDisplay->windows) {
        for (i = 0; i < PREVIEW_WINDOW_COUNT; i++) {
            Window_Remove(&previewDisplay->windows[i]);
        }

        Heap_Free(previewDisplay->windows);
        previewDisplay->windows = NULL;
    }

    if (previewDisplay->dexNumChars) {
        FontSpecialChars_Free(previewDisplay->dexNumChars);
    }

    if (previewDisplay->levelChars) {
        FontSpecialChars_Free(previewDisplay->levelChars);
    }

    if (previewDisplay->maleGenderText) {
        String_Free(previewDisplay->maleGenderText);
    }

    if (previewDisplay->femaleGenderText) {
        String_Free(previewDisplay->femaleGenderText);
    }

    if (previewDisplay->monSprite) {
        PokemonSprite_Delete(previewDisplay->monSprite);
        previewDisplay->monSprite = NULL;
    }

    if (previewDisplay->infoFrameCellBankBuffer) {
        Heap_Free(previewDisplay->infoFrameCellBankBuffer);
    }

    if (previewDisplay->infoFrameSprite) {
        Sprite_Delete(previewDisplay->infoFrameSprite);
    }

    if (previewDisplay->typeIconCellBankBuffer) {
        Heap_Free(previewDisplay->typeIconCellBankBuffer);
    }

    for (i = 0; i < MAX_TYPES; i++) {
        if (previewDisplay->typeIconSprites[i] != NULL) {
            Sprite_Delete(previewDisplay->typeIconSprites[i]);
        }
    }

    PCMonPreviewDisplay_StopRotation(previewDisplay);
}

void PCMonPreviewDisplay_UpdateAnimation(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->isActive) {
        PokemonSpriteManager_UpdateCharAndPltt(previewDisplay->monSpriteManager);
    }
}

void PCMonPreviewDisplay_CreatePlaceholderSprite(PCMonPreviewDisplay *previewDisplay)
{
    PokemonSpriteTemplate spriteTemplate;

    BuildPokemonSpriteTemplate(&spriteTemplate, 1, 0, 0, 0, 0, 0);
    previewDisplay->monSprite = PokemonSpriteManager_CreateSprite(previewDisplay->monSpriteManager, &spriteTemplate, 44, 84, 0, 0, NULL, NULL);
}

BOOL PCMonPreviewDisplay_IsPlaceholderSpriteDeleted(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->monSprite) {
        PokemonSprite_Delete(previewDisplay->monSprite);
        previewDisplay->monSprite = NULL;
        return FALSE;
    }

    return TRUE;
}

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

BOOL PCMonPreviewDisplay_IsRefreshDone(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_UpdateMarkings(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_DrawMarkings(PCMonPreviewDisplay *previewDisplay, u8 markings);

void PCMonPreviewDisplay_UpdateHeldItem(PCMonPreviewDisplay *previewDisplay);

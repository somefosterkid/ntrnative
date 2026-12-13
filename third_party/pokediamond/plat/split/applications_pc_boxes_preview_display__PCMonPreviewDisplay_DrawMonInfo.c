#include "names/plat_applications_pc_boxes_preview_display__PCMonPreviewDisplay_LoadGraphics.h"
#include "error_handling.h"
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

static void PCMonPreviewDisplay_CreateInfoSprites(PCMonPreviewDisplay *previewDisplay);
static void PCMonPreviewDisplay_StartRotation(PCMonPreviewDisplay *previewDisplay);
static void PCMonPreviewDisplay_StopRotation(PCMonPreviewDisplay *previewDisplay);
static void PCMonPreviewDisplay_ResetRotation(PCMonPreviewDisplay *previewDisplay);
static void PCMonPreviewDisplay_FreezeRotation(PCMonPreviewDisplay *previewDisplay);
static void PCMonPreviewDisplay_RotationTask(SysTask *unused, void *param);
static void PCMonPreviewDisplay_ScrollTypeIcons(PCMonPreviewDisplay *previewDisplay, fx32 scrollY);
static void PCMonPreviewDisplay_HideTypeIcons(PCMonPreviewDisplay *previewDisplay);
static void RotationTaskState_DrawScrollPages(RotationTaskState *rtState);
static void PCMonPreviewDisplay_DrawRotationPage(Window *window, PCMonPreviewDisplay *previewDisplay, u32 page, u32 row);
void PCMonPreviewDisplay_DrawMonInfo(PCMonPreviewDisplay *previewDisplay);
static void PCMonPreviewDisplay_DrawMarkings(PCMonPreviewDisplay *previewDisplay, u8 markings);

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

BOOL PCMonPreviewDisplay_IsRefreshDone(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_UpdateMarkings(PCMonPreviewDisplay *previewDisplay);

void PCMonPreviewDisplay_DrawMarkings(PCMonPreviewDisplay *previewDisplay, u8 markings);

void PCMonPreviewDisplay_UpdateHeldItem(PCMonPreviewDisplay *previewDisplay);

// D/P BoxPokemon_BuildSpriteTemplate: no preferDP parameter yet
void sub_02068B70(PokemonSpriteTemplate *spriteTemplate, BoxPokemon *boxMon, u8 face);

void PCMonPreviewDisplay_DrawMonInfo(PCMonPreviewDisplay *previewDisplay)
{
    PokemonSpriteTemplate spriteTemplate;
    const PCMonPreview *preview = BoxApp_GetPCMonPreview(previewDisplay->boxApp);

    Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_SPECIES], FONT_SYSTEM, preview->speciesName, 2, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_SPECIES, NULL);
    Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], FONT_SYSTEM, preview->nickname, 2, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_NICKNAME, NULL);
    Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], FONT_SYSTEM, preview->nickname, 2, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_NICKNAME, NULL);

    switch (preview->gender) {
    case GENDER_MALE:
        Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], FONT_SYSTEM, previewDisplay->maleGenderText, 70, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_MALE, NULL);
        break;
    case GENDER_FEMALE:
        Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_NICKNAME], FONT_SYSTEM, previewDisplay->femaleGenderText, 70, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_FEMALE, NULL);
        break;
    }

    if (preview->isEgg == FALSE) {
        Text_AddPrinterWithParamsAndColor(&previewDisplay->windows[PREVIEW_WINDOW_INFO], FONT_SYSTEM, preview->heldItemName, 0, 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_PREVIEW_INFO, NULL);

        if (preview->dexNum) {
            FontSpecialChars_DrawPartyScreenText(previewDisplay->dexNumChars, 2, preview->dexNum, 3, 2, &(previewDisplay->windows[PREVIEW_WINDOW_DEX_NUM]), 0, 0);
        }

        FontSpecialChars_DrawPartyScreenText(previewDisplay->levelChars, 1, preview->level, 3, 1, &(previewDisplay->windows[PREVIEW_WINDOW_NICKNAME]), 0, 16);
    }

    sub_02068B70(&spriteTemplate, preview->mon, 2);
    previewDisplay->monSprite = PokemonSpriteManager_CreateSprite(previewDisplay->monSpriteManager, &spriteTemplate, 44, 84, 0, 0, NULL, NULL);
    PCMonPreviewDisplay_DrawMarkings(previewDisplay, preview->markings);
}

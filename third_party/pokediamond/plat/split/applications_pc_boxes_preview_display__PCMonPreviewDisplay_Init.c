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
static void PCMonPreviewDisplay_DrawMonInfo(PCMonPreviewDisplay *previewDisplay);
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


/* D/P PCMonPreviewDisplay_Init: Platinum PCMonPreviewDisplay_Init; D/P loads by NARC id (18 = graphic/box), no open NARC handle */
BOOL PCMonPreviewDisplay_Init(PCMonPreviewDisplay *previewDisplay, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList, const MessageLoader *msgLoader)
{
    if (BoxApp_GetBoxMode(boxApp) == PC_MODE_COMPARE) {
        previewDisplay->isActive = FALSE;
        return TRUE;
    }

    previewDisplay->boxGraphics = boxGraphics;
    previewDisplay->bgConfig = bgConfig;
    previewDisplay->boxApp = boxApp;
    previewDisplay->spriteList = spriteList;
    previewDisplay->windows = NULL;
    previewDisplay->rotationTask = NULL;
    previewDisplay->monSprite = NULL;
    previewDisplay->monSpriteManager = BoxGraphics_GetMonSpriteManager(boxGraphics);
    previewDisplay->dexNumChars = FontSpecialChars_Init(9, 6, 15, HEAP_ID_BOX_GRAPHICS);
    previewDisplay->levelChars = FontSpecialChars_Init(1, 2, 15, HEAP_ID_BOX_GRAPHICS);
    previewDisplay->infoFrameCellBankBuffer = Graphics_GetCellBank(18, 16, 1, &(previewDisplay->infoFrameCellBank), HEAP_ID_BOX_GRAPHICS);
    previewDisplay->infoFrameSprite = NULL;
    previewDisplay->maleGenderText = MessageLoader_GetNewString(msgLoader, 21);
    previewDisplay->femaleGenderText = MessageLoader_GetNewString(msgLoader, 22);
    previewDisplay->typeIconCellBankBuffer = Graphics_GetCellBank(TypeIcon_GetNARC(), TypeIcon_GetCell(), 1, &(previewDisplay->typeIconCellBank), HEAP_ID_BOX_GRAPHICS);

    for (int i = 0; i < MAX_TYPES; i++) {
        previewDisplay->typeIconSprites[i] = NULL;
    }

    previewDisplay->isActive = TRUE;

    return TRUE;
}

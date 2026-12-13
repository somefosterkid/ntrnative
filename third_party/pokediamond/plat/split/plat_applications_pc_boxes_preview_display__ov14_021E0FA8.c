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

void PCMonPreviewDisplay_CreateInfoSprites(PCMonPreviewDisplay *previewDisplay)
{
    NNSG2dImageProxy imageProxy;
    SpriteResourcesHeader srHeader;
    enum NarcID narcID;
    u32 iconChar, i;

    narcID = TypeIcon_GetNARC();
    iconChar = TypeIcon_GetChar(2);

    Graphics_LoadPalette(narcID, TypeIcon_GetPlttSrc(), 1, 10 * 0x20, 0x20 * 3, HEAP_ID_BOX_GRAPHICS);

    for (i = 0; i < MAX_TYPES; i++) {
        NNS_G2dInitImageProxy(&imageProxy);
        Graphics_LoadImageMappingAndSetVramMode(narcID, iconChar, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, (1504 + (8 * i)) * 0x20, 10, &imageProxy);
        SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, BoxGraphics_GetImagePaletteProxy(previewDisplay->boxGraphics), previewDisplay->typeIconCellBank, NULL, 3);

        previewDisplay->typeIconSprites[i] = BoxGraphics_CreateSprite(previewDisplay->spriteList, &srHeader, 24 + 36 * i, 176, 46, NNS_G2D_VRAM_TYPE_2DMAIN);
        GF_ASSERT(previewDisplay->typeIconSprites[i] != NULL);

        Sprite_SetDrawFlag(previewDisplay->typeIconSprites[i], FALSE);
    }

    NNS_G2dInitImageProxy(&imageProxy);

    Graphics_LoadImageMapping(NARC_INDEX_GRAPHIC__BOX, 15, 1, 0, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 1480 * 0x20, 10, &imageProxy);
    SpriteResourcesHeader_InitFromProxies(&srHeader, &imageProxy, BoxGraphics_GetImagePaletteProxy(previewDisplay->boxGraphics), previewDisplay->infoFrameCellBank, NULL, 3);

    previewDisplay->infoFrameSprite = BoxGraphics_CreateSprite(previewDisplay->spriteList, &srHeader, 56, 176, 47, NNS_G2D_VRAM_TYPE_2DMAIN);
}

void PCMonPreviewDisplay_StartRotation(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->rotationTask == NULL) {
        RotationTaskState *rtState = Heap_Alloc(HEAP_ID_BOX_GRAPHICS, sizeof(RotationTaskState));

        if (rtState) {
            const PCMonPreview *preview = BoxApp_GetPCMonPreview(previewDisplay->boxApp);

            rtState->step = (preview->isEgg) ? ROTATION_STEP_FROZEN : ROTATION_STEP_CHECK_AVAILABLE;
            rtState->previewDisplay = previewDisplay;
            previewDisplay->rotationTask = SysTask_Start(PCMonPreviewDisplay_RotationTask, rtState, 1);
        } else {
            GF_ASSERT(FALSE);
        }
    }
}

void PCMonPreviewDisplay_StopRotation(PCMonPreviewDisplay *previewDisplay)
{
    if (previewDisplay->rotationTask) {
        Heap_Free(SysTask_GetParam(previewDisplay->rotationTask));
        SysTask_Done(previewDisplay->rotationTask);
        previewDisplay->rotationTask = NULL;
    }
}

void PCMonPreviewDisplay_ResetRotation(PCMonPreviewDisplay *previewDisplay)
{
    RotationTaskState *rtState = SysTask_GetParam(previewDisplay->rotationTask);

    if (rtState) {
        const PCMonPreview *preview = BoxApp_GetPCMonPreview(previewDisplay->boxApp);

        rtState->step = (preview->isEgg) ? ROTATION_STEP_FROZEN : ROTATION_STEP_CHECK_AVAILABLE;
        PCMonPreviewDisplay_HideTypeIcons(previewDisplay);
    }
}

void PCMonPreviewDisplay_FreezeRotation(PCMonPreviewDisplay *previewDisplay)
{
    RotationTaskState *rtState = SysTask_GetParam(previewDisplay->rotationTask);

    if (rtState) {
        rtState->step = ROTATION_STEP_FROZEN;
        PCMonPreviewDisplay_HideTypeIcons(previewDisplay);
    }
}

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

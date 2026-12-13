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
void PCMonPreviewDisplay_RotationTask(SysTask *unused, void *param);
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

void PCMonPreviewDisplay_RotationTask(SysTask *unused, void *param)
{
    RotationTaskState *rtState = (RotationTaskState *)param;
    PCMonPreviewDisplay *previewDisplay = rtState->previewDisplay;

    switch (rtState->step) {
    case ROTATION_STEP_CHECK_AVAILABLE:
        if (BoxApp_IsMonAvailableToCursor(previewDisplay->boxApp) == FALSE) {
            break;
        }

        rtState->page = ROTATION_PAGE_HELD_ITEM;
        rtState->step = ROTATION_STEP_DRAW_PAGE;
    case ROTATION_STEP_DRAW_PAGE:
        PCMonPreviewDisplay_DrawRotationPage(&previewDisplay->windows[PREVIEW_WINDOW_INFO], previewDisplay, rtState->page, 0);
        Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_INFO]);
        rtState->displayTicks = 0;
        rtState->step = ROTATION_STEP_HOLD;
        break;
    case ROTATION_STEP_HOLD:
        if (++(rtState->displayTicks) > 80) {
            RotationTaskState_DrawScrollPages(rtState);
            rtState->displayTicks = 0;
            rtState->scrollOffset = 0;
            rtState->step = ROTATION_STEP_SCROLL;
        }
        break;
    case ROTATION_STEP_SCROLL:
        rtState->scrollOffset += 4;

        PCMonPreviewDisplay_ScrollTypeIcons(previewDisplay, 4 << FX32_SHIFT);
        Window_Scroll(&previewDisplay->windows[PREVIEW_WINDOW_INFO], 0, 4, 0x0);
        Window_LoadTiles(&previewDisplay->windows[PREVIEW_WINDOW_INFO]);

        if (rtState->scrollOffset >= 16) {
            if (rtState->page == ROTATION_PAGE_TYPES) {
                PCMonPreviewDisplay_HideTypeIcons(previewDisplay);
            }

            if (++(rtState->page) >= ROTATION_PAGE_COUNT) {
                rtState->page = ROTATION_PAGE_HELD_ITEM;
            }

            rtState->scrollOffset = 0;
            rtState->displayTicks = 0;
            rtState->step = ROTATION_STEP_HOLD;
        }
        break;
    case ROTATION_STEP_FROZEN:
        break;
    }
}

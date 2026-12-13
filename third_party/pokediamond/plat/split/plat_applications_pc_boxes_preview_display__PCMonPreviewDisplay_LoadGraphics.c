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

void PCMonPreviewDisplay_LoadGraphics(PCMonPreviewDisplay *previewDisplay)
{
    static const WindowTemplate windowTemplate[] = {
        { 2, 0, 1, 10, 2, 1, 288 },
        { 2, 5, 3, 5, 1, 1, 308 },
        { 2, 0, 16, 10, 3, 3, 313 },
        { 2, 1, 21, 12, 4, 1, 343 }
    };

    if (previewDisplay->isActive == FALSE) {
        return;
    }

    previewDisplay->windows = Window_New(HEAP_ID_BOX_GRAPHICS, PREVIEW_WINDOW_COUNT);

    if (previewDisplay->windows) {
        for (int i = 0; i < PREVIEW_WINDOW_COUNT; i++) {
            Window_AddFromTemplate(previewDisplay->bgConfig, &previewDisplay->windows[i], &windowTemplate[i]);

            if (i != PREVIEW_WINDOW_INFO) {
                Window_PutToTilemap(&previewDisplay->windows[i]);
            } else {
                Window_PutRectToTilemap(&previewDisplay->windows[i], 12, 2);
            }
        }

        Bg_CopyTilemapBufferToVRAM(previewDisplay->bgConfig, 2);
    }

    PCMonPreviewDisplay_CreateInfoSprites(previewDisplay);
    PCMonPreviewDisplay_StartRotation(previewDisplay);
}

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

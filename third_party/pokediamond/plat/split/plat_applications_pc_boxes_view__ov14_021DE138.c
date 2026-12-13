#include "applications/pc_boxes/view.h"

#include <nitro.h>

#include "generated/species.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

static const struct {
    u8 tilemapMember;
    u8 tileMember;
    u8 plttMember;
} sWallpaperNarcMembers[] = {
    { 30, 29, 28 },
    { 33, 32, 31 },
    { 36, 35, 34 },
    { 39, 38, 37 },
    { 42, 41, 40 },
    { 45, 44, 43 },
    { 48, 47, 46 },
    { 51, 50, 49 },
    { 54, 53, 52 },
    { 57, 56, 55 },
    { 60, 59, 58 },
    { 63, 62, 61 },
    { 66, 65, 64 },
    { 69, 68, 67 },
    { 72, 71, 70 },
    { 75, 74, 73 },
    { 78, 77, 76 },
    { 81, 80, 79 },
    { 84, 83, 82 },
    { 87, 86, 85 },
    { 90, 89, 88 },
    { 93, 92, 91 },
    { 96, 95, 94 },
    { 99, 98, 97 },
    { 102, 101, 100 },
    { 105, 104, 103 },
    { 108, 107, 106 },
    { 111, 110, 109 },
    { 114, 113, 112 },
    { 117, 116, 115 },
    { 120, 119, 118 },
    { 123, 122, 121 },
};

typedef struct WallpaperChangeFlashTask {
    BoxView *boxView;
    s16 currentIndex;
    s16 targetIndex;
    s16 step;
    s16 tickDelay;
    u32 plttOffset;
} WallpaperChangeFlashTask;

static void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot);
void BoxView_LoadWallpaperPltt(BoxView *boxView, const BoxCustomization *customization, int plttSlot, BOOL refreshNow);
void BoxView_LoadWallpaperTiles(BoxView *boxView, const BoxCustomization *customization, int tileStart);
void BoxView_LoadWallpaperTilemap(BoxView *boxView, const BoxCustomization *customization, u32 tilemapRow, u32 tileOffset, u32 plttSlot);
static void BoxView_ScrollTask(SysTask *task, void *param);
static void BoxView_ScrollVBlankTask(SysTask *task, void *param);
static void BoxView_InitIconScrollPositions(BoxView *boxView, fx32 stepX, s32 distanceX);
static void BoxView_StepIconScroll(BoxView *boxView, fx32 stepX);
static void BoxView_CreateColumnIcons(BoxView *boxView, MonIcon *icon, int iconX, int col);
static void BoxView_DeleteColumnIcons(BoxView *boxView, MonIcon *monIcon, int col);
static void BoxView_PrepareIconData(BoxView *boxView, u32 boxID);
static void BoxView_StartWallpaperChangeFlash(BoxView *boxView, int startIndex, int targetIndex, u32 plttOffset);
static void BoxView_WallpaperChangeFlashTask(SysTask *task, void *param);
static void BoxView_OnWallpaperChangeFlashDone(void *param);
static void BoxView_ReloadWallpaperTask(SysTask *task, void *param);
static void BoxView_StartWallpaperReload(BoxView *boxView);
static u32 BoxView_GetIconPriority(u32 boxPos);
static void BoxView_CreateAllIcons(BoxView *boxView, MonIconHelper *monIconHelper, u32 boxID, u32 page, s32 distanceX, MonIcon *boxIcon);
static void BoxView_UpdateOutgoingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);
static void BoxView_UpdateIncomingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);
static void BoxView_SnapIconsToGrid(BoxView *boxView, MonIcon *monIcon);
static void BoxView_WriteWallpaperTilemap(u16 *buffer, const u16 *screenData, u32 tilemapRow, u32 tileOffset, u32 plttSlot);
static void BoxView_UpdateIconForm(BoxView *boxView, u32 posInBox);

extern const u16 sPagePlttSlot[2];

BOOL BoxView_Init(BoxView *boxView, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *unused);

void BoxView_Free(BoxView *boxView);

void BoxView_InitBgScroll(BoxView *boxView);

void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot);

void BoxView_Show(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection, BOOL refreshNow);

void BoxView_LoadWallpaperPltt(BoxView *boxView, const BoxCustomization *customization, int plttSlot, BOOL refreshNow)
{
    NNSG2dPaletteData *plttData;
    void *buffer = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__BOX, sWallpaperNarcMembers[customization->wallpaper].plttMember, &plttData, HEAP_ID_BOX_GRAPHICS);

    if (buffer) {
        int i;
        fx32 blendAmount;

        if (refreshNow) {
            DC_FlushRange(plttData->pRawData, 0x20);
            GX_LoadBGPltt(plttData->pRawData, plttSlot * 0x20, 0x20);
        }

        for (i = 0, blendAmount = 0; i < 8; i++) {
            BoxGraphics_BlendPltt(plttData->pRawData, boxView->unk_5860[i], 16, 0x7fff, (blendAmount >> FX32_SHIFT));
            blendAmount += ((16 << FX32_SHIFT) / 8);
        }

        BoxGraphics_BlendPltt(plttData->pRawData, boxView->unk_5860[i], 16, 0x7fff, 16);
        DC_FlushRange(boxView->unk_5860, sizeof(boxView->unk_5860));
        Heap_Free(buffer);
    }
}

void BoxView_LoadWallpaperTiles(BoxView *boxView, const BoxCustomization *customization, int tileStart)
{
    void *data = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__BOX, sWallpaperNarcMembers[customization->wallpaper].tileMember, TRUE, HEAP_ID_BOX_GRAPHICS, TRUE);

    if (data != NULL) {
        NNSG2dCharacterData *charData;

        if (NNS_G2dGetUnpackedBGCharacterData(data, &charData)) {
            Window *window;

            window = Window_New(HEAP_ID_BOX_GRAPHICS, 1);

            if (window) {
                window->bgConfig = boxView->bgConfig;
                window->width = 21;
                window->height = 4;
                window->pixels = charData->pRawData;

                u32 nameWidth = Font_CalcStringWidth(FONT_SYSTEM, customization->name, 0);
                u32 textX = 84 - (nameWidth / 2);

                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, customization->name, textX, 13, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_WALLPAPER_BOX_NAME, NULL);
                Heap_Free(window);
            }

            Bg_LoadTiles(boxView->bgConfig, 3, charData->pRawData, charData->szByte, tileStart);
        }

        Heap_Free(data);
    }
}

void BoxView_LoadWallpaperTilemap(BoxView *boxView, const BoxCustomization *customization, u32 tilemapRow, u32 tileOffset, u32 plttSlot);

void BoxView_StartScroll(BoxView *boxView, const BoxCustomization *customization, int boxChangeDirection);

BOOL BoxView_IsScrollDone(BoxView *boxView);

void BoxView_ScrollTask(SysTask *task, void *param);

void BoxView_ScrollVBlankTask(SysTask *task, void *param);

void BoxView_InitIconScrollPositions(BoxView *boxView, fx32 stepX, s32 distanceX);

void BoxView_StepIconScroll(BoxView *boxView, fx32 stepX);

void BoxView_CreateColumnIcons(BoxView *boxView, MonIcon *icon, int iconX, int col);

void BoxView_DeleteColumnIcons(BoxView *boxView, MonIcon *monIcon, int col);

void BoxView_PrepareIconData(BoxView *boxView, u32 boxID);

void BoxView_StartWallpaperChangeFlash(BoxView *boxView, int startIndex, int targetIndex, u32 plttOffset);

void BoxView_WallpaperChangeFlashTask(SysTask *task, void *param);

void BoxView_OnWallpaperChangeFlashDone(void *param);

extern int sWallpaperReloadStep;

void BoxView_ReloadWallpaperTask(SysTask *task, void *param);

void BoxView_StartWallpaperReload(BoxView *boxView);

void BoxView_StartWallpaperChange(BoxView *boxView);

BOOL BoxView_IsWallpaperChangeDone(BoxView *boxView);

void BoxView_PickUpIcon(BoxView *boxView, u32 boxPos, s32 tileOffset, MonIcon *monIcon);

void BoxView_PlaceDownIcon(BoxView *boxView, u32 boxPos, const MonIcon *monIcon);

MonIcon *BoxView_GetIcon(BoxView *boxView, u32 posInBox);

void BoxView_CreateMissingIcons(BoxView *boxView);

u32 BoxView_GetIconPriority(u32 boxPos);

void BoxView_CreateAllIcons(BoxView *boxView, MonIconHelper *monIconHelper, u32 boxID, u32 page, s32 distanceX, MonIcon *boxIcon);

void BoxView_UpdateOutgoingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);

void BoxView_UpdateIncomingIconPositions(BoxView *boxView, MonIcon *icons, u32 scrollStep);

void BoxView_SnapIconsToGrid(BoxView *boxView, MonIcon *monIcon);

void BoxView_WriteWallpaperTilemap(u16 *buffer, const u16 *screenData, u32 tilemapRow, u32 tileOffset, u32 plttSlot);

void BoxView_StartReleaseMonAnimation(BoxView *boxView, u32 boxCursorPosition);

BOOL BoxView_IsReleaseMonAnimationDone(BoxView *boxView);

void BoxView_UpdateMarkingsTransparency(BoxView *boxView);

void BoxView_UpdateHeldItemIcon(BoxView *boxView, u32 posInBox, u32 item);

void BoxView_UpdateIconForm(BoxView *boxView, u32 posInBox);

void BoxView_UpdateMarkingsIcon(BoxView *boxView);

void BoxView_ApplyMultiSelectMonShading(BoxView *boxView);

void BoxView_ClearMultiSelectShading(BoxView *boxView);

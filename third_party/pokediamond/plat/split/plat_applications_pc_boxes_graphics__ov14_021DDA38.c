#include "applications/pc_boxes/graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/buttons_graphics.h"
#include "applications/pc_boxes/compare_graphics.h"
#include "applications/pc_boxes/cursor_graphics.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/dial_graphics.h"
#include "applications/pc_boxes/icon_helper.h"
#include "applications/pc_boxes/item_icon_graphics.h"
#include "applications/pc_boxes/menu_graphics.h"
#include "applications/pc_boxes/party_graphics.h"
#include "applications/pc_boxes/popup_graphics.h"
#include "applications/pc_boxes/preview_display.h"
#include "applications/pc_boxes/view.h"

#include "bg_window.h"
#include "enums.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct BoxGraphicsTaskHeader {
    enum BoxGraphicsFunction function;
    u16 slotIndex;
    u16 state;
    u16 frameCounter;
    u16 unused_0A;
    BoxGraphics *boxGraphics;
    void *unread_10;
} BoxGraphicsTaskHeader;

static void BoxGraphics_DrawScene(SysTask *unused, void *param);
static void BoxGraphicsTaskHeader_Free(BoxGraphicsTaskHeader *header);
static void BoxGraphics_VBlankTask(SysTask *unused, void *param);
static void BoxGraphics_ShowBoxScreen(SysTask *unused, void *param);
static void BoxGraphics_ScreenFadeBothToBlackLogIn(SysTask *unused, void *param);
static void BoxGraphics_ScreenFadeInReturnToBox(SysTask *unused, void *param);
static void BoxGraphics_ScreenFadeOutToOtherApp(SysTask *unused, void *param);
static void BoxGraphics_ChangeToNewBox(SysTask *unused, void *param);
static void BoxGraphics_MoveCursor(SysTask *unused, void *param);
static void BoxGraphics_PreviewMon(SysTask *unused, void *param);
static void BoxGraphics_UpdateMarkingsIcon(SysTask *unused, void *param);
static void BoxGraphics_ClearMonPreview(SysTask *unused, void *param);
static void BoxGraphics_PickUpMonIntoCursor(SysTask *unused, void *param);
static void BoxGraphics_PlaceMonDownFromCursor(SysTask *unused, void *param);
static void BoxGraphics_PlayShiftMonAnimation(SysTask *unused, void *param);
static void BoxGraphics_StoreMonFromCursor(SysTask *unused, void *param);
static void BoxGraphics_StoreMonFromParty(SysTask *unused, void *param);
static void BoxGraphics_PlayReleaseCursorMonAnimation(SysTask *unused, void *param);
static void BoxGraphics_PlayReleaseBoxMonAnimation(SysTask *unused, void *param);
static void BoxGraphics_PlayReleasePartyMonAnimation(SysTask *unused, void *param);
static void BoxGraphics_DisplayItemInfo(SysTask *unused, void *param);
static void BoxGraphics_CloseItemInfo(SysTask *unused, void *param);
static void BoxGraphics_PlayTakeItemAnimation(SysTask *unused, void *param);
static void BoxGraphics_PlayGiveItemAnimation(SysTask *unused, void *param);
static void BoxGraphics_PlaySwitchItemAnimation(SysTask *unused, void *param);
static void BoxGraphics_UpdateHeldItemIcon(SysTask *unused, void *param);
static void BoxGraphics_ItemShrinkToNothing(SysTask *unused, void *param);
static void BoxGraphics_DisplayBoxMessage(SysTask *unused, void *param);
static void BoxGraphics_ShowMenu(SysTask *unused, void *param);
static void BoxGraphics_CloseMessageBox(SysTask *unused, void *param);
static void BoxGraphics_CloseMenu(SysTask *unused, void *param);
static void BoxGraphics_UpdateMenuCursor(SysTask *unused, void *param);
static void BoxGraphics_UpdateMenuMarkings(SysTask *unused, void *param);
static void BoxGraphics_ShowBoxSelectionPopup(SysTask *unused, void *param);
static void BoxGraphics_ScrollBoxSelectionPopup(SysTask *unused, void *param);
static void BoxGraphics_CloseBoxSelectionPopup(SysTask *unused, void *param);
static void BoxGraphics_TransitionWallpaper(SysTask *unused, void *param);
static void BoxGraphics_PressBoxButton(SysTask *unused, void *param);
static void BoxGraphics_OpenPartyPopup(SysTask *unused, void *param);
static void BoxGraphics_ClosePartyPopup(SysTask *unused, void *param);
static void BoxGraphics_PlayAdjustPartyAnimation(SysTask *unused, void *param);
static void BoxGraphics_FinishAdjustPartyAnimation(SysTask *unused, void *param);
static void BoxGraphics_SetMonMarkingsTransparency(SysTask *unused, void *param);
static void BoxGraphics_OpenOrCloseSelectedDial(SysTask *unused, void *param);
static void BoxGraphics_UpdateSelectedDial(SysTask *unused, void *param);
static void BoxGraphics_UpdateMarkingsTouchButton(SysTask *unused, void *param);
static void BoxGraphics_UpdateCursorPalette(SysTask *unused, void *param);
static void BoxGraphics_StartDrawMultiSelect(SysTask *unused, void *param);
static void BoxGraphics_ClearMultiSelectShading(SysTask *unused, void *param);
static void BoxGraphics_ApplyMultiSelectMonShading(SysTask *unused, void *param);
static void BoxGraphics_PickUpMultiSelectedMonsIntoCursor(SysTask *unused, void *param);
static void BoxGraphics_SetCompareSlotTab(SysTask *unused, void *param);
static void BoxGraphics_SwitchCompareSlotTab(SysTask *unused, void *param);
static void BoxGraphics_TransitionCompareMode(SysTask *unused, void *param);
static void BoxGraphics_ScreenFadeBothToBlackLogOff(SysTask *unused, void *param);
void BoxGraphics_InitBackground(BoxGraphics *boxGraphics, const BoxApplication *boxApp);
void BoxGraphics_LoadGraphics(BoxGraphics *boxGraphics, const BoxApplication *boxApp);
void BoxGraphics_Init3D(void);
static void BoxGraphics_LoadSpriteGraphics(BoxGraphics *boxGraphics, const BoxApplication *unused);
static int BoxGraphics_GetBoxMoveDirection(u32 param0, u32 param1);
static void BoxGraphics_ResetDeferredFrees(void);
static void BoxGraphics_ProcessDeferredFrees(void);

extern const struct {
    SysTaskFunc sysTaskFunc;
    u32 extraDataSize;
} sBoxGraphicsTaskHandlers[];

BOOL BoxGraphics_Load(BoxGraphics **dest, const BoxApplication *boxApp, const BoxApplicationManager *boxAppMan);

void BoxGraphics_DrawScene(SysTask *unused, void *param);

void BoxGraphics_Free(BoxGraphics *boxGraphics);

void BoxGraphics_TaskHandler(BoxGraphics *boxGraphics, enum BoxGraphicsFunction function);

BOOL BoxGraphics_IsSysTaskDone(BoxGraphics *boxGraphics, enum BoxGraphicsFunction function);

BOOL BoxGraphics_CheckAllTasksDone(BoxGraphics *boxGraphics);

void BoxGraphicsTaskHeader_Free(BoxGraphicsTaskHeader *header);

void BoxGraphics_VBlankTask(SysTask *unused, void *param);

void BoxGraphics_ShowBoxScreen(SysTask *unused, void *param);

void BoxGraphics_ScreenFadeBothToBlackLogIn(SysTask *unused, void *param);

void BoxGraphics_ScreenFadeInReturnToBox(SysTask *unused, void *param);

void BoxGraphics_ScreenFadeOutToOtherApp(SysTask *unused, void *param);

void BoxGraphics_ChangeToNewBox(SysTask *unused, void *param);

void BoxGraphics_MoveCursor(SysTask *unused, void *param);

void BoxGraphics_PreviewMon(SysTask *unused, void *param);

void BoxGraphics_UpdateMarkingsIcon(SysTask *unused, void *param);

void BoxGraphics_ClearMonPreview(SysTask *unused, void *param);

void BoxGraphics_PickUpMonIntoCursor(SysTask *unused, void *param);

void BoxGraphics_PlaceMonDownFromCursor(SysTask *unused, void *param);

void BoxGraphics_PlayShiftMonAnimation(SysTask *unused, void *param);

void BoxGraphics_StoreMonFromCursor(SysTask *unused, void *param);

void BoxGraphics_StoreMonFromParty(SysTask *unused, void *param);

void BoxGraphics_PlayReleaseCursorMonAnimation(SysTask *unused, void *param);

void BoxGraphics_PlayReleaseBoxMonAnimation(SysTask *unused, void *param);

void BoxGraphics_PlayReleasePartyMonAnimation(SysTask *unused, void *param);

void BoxGraphics_DisplayItemInfo(SysTask *unused, void *param);

void BoxGraphics_CloseItemInfo(SysTask *unused, void *param);

void BoxGraphics_PlayTakeItemAnimation(SysTask *unused, void *param);

void BoxGraphics_PlayGiveItemAnimation(SysTask *unused, void *param);

void BoxGraphics_PlaySwitchItemAnimation(SysTask *unused, void *param);

void BoxGraphics_UpdateHeldItemIcon(SysTask *unused, void *param);

void BoxGraphics_ItemShrinkToNothing(SysTask *unused, void *param);

void BoxGraphics_DisplayBoxMessage(SysTask *unused, void *param);

void BoxGraphics_ShowMenu(SysTask *unused, void *param);

void BoxGraphics_CloseMessageBox(SysTask *unused, void *param);

void BoxGraphics_CloseMenu(SysTask *unused, void *param);

void BoxGraphics_UpdateMenuCursor(SysTask *unused, void *param);

void BoxGraphics_UpdateMenuMarkings(SysTask *unused, void *param);

void BoxGraphics_ShowBoxSelectionPopup(SysTask *unused, void *param);

void BoxGraphics_ScrollBoxSelectionPopup(SysTask *unused, void *param);

void BoxGraphics_CloseBoxSelectionPopup(SysTask *unused, void *param);

void BoxGraphics_TransitionWallpaper(SysTask *unused, void *param);

void BoxGraphics_PressBoxButton(SysTask *unused, void *param);

void BoxGraphics_OpenPartyPopup(SysTask *unused, void *param);

void BoxGraphics_ClosePartyPopup(SysTask *unused, void *param);

void BoxGraphics_PlayAdjustPartyAnimation(SysTask *unused, void *param);

void BoxGraphics_FinishAdjustPartyAnimation(SysTask *unused, void *param);

void BoxGraphics_SetMonMarkingsTransparency(SysTask *unused, void *param);

void BoxGraphics_OpenOrCloseSelectedDial(SysTask *unused, void *param);

void BoxGraphics_UpdateSelectedDial(SysTask *unused, void *param);

void BoxGraphics_UpdateMarkingsTouchButton(SysTask *unused, void *param);

void BoxGraphics_UpdateCursorPalette(SysTask *unused, void *param);

void BoxGraphics_StartDrawMultiSelect(SysTask *unused, void *param);

void BoxGraphics_ClearMultiSelectShading(SysTask *unused, void *param);

void BoxGraphics_ApplyMultiSelectMonShading(SysTask *unused, void *param);

void BoxGraphics_PickUpMultiSelectedMonsIntoCursor(SysTask *unused, void *param);

void BoxGraphics_SetCompareSlotTab(SysTask *unused, void *param);

void BoxGraphics_SwitchCompareSlotTab(SysTask *unused, void *param);

void BoxGraphics_TransitionCompareMode(SysTask *unused, void *param);

void BoxGraphics_ScreenFadeBothToBlackLogOff(SysTask *unused, void *param);

void BoxGraphics_InitBackground(BoxGraphics *boxGraphics, const BoxApplication *boxApp)
{
    static const GXBanks vramBanks = {
        GX_VRAM_BG_128_B,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_0_A,
        GX_VRAM_TEXPLTT_01_FG
    };

    static const GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_3D,
    };

    static const BgTemplate unusedBgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = 0,
        .charBase = 0,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate mainBg1Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x18000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate mainBg2Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate mainBg3Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x1000,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate subBg0Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate subBg1Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate subBg2Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_512x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate subBg3Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate compareSubBg1Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    static const BgTemplate compareSubBg2Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x0,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    GXLayers_SetBanks(&vramBanks);

    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);

    SetAllGraphicsModes(&graphicsModes);
    Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_MAIN_1, &mainBg1Template, 0);
    Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_MAIN_2, &mainBg2Template, 0);
    Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_MAIN_3, &mainBg3Template, 0);

    if (BoxApp_GetBoxMode(boxApp) != PC_MODE_COMPARE) {
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_0, &subBg0Template, 0);
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_1, &subBg1Template, 0);
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_2, &subBg2Template, 0);
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_3, &subBg3Template, 0);
    } else {
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_0, &subBg0Template, 0);
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_1, &compareSubBg1Template, 0);
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_2, &compareSubBg2Template, 0);
        Bg_InitFromTemplate(boxGraphics->bgConfig, BG_LAYER_SUB_3, &subBg3Template, 0);
    }

    BoxGraphics_Init3D();
}

void BoxGraphics_LoadGraphics(BoxGraphics *boxGraphics, const BoxApplication *boxApp);

void BoxGraphics_Init3D(void);

void BoxGraphics_LoadSpriteGraphics(BoxGraphics *boxGraphics, const BoxApplication *unused);

int BoxGraphics_GetBoxMoveDirection(u32 sourceBoxID, u32 destBoxID);

SysTask *BoxGraphics_StartVBlankTask(SysTaskFunc callback, void *param, u32 priority);

NNSG2dImagePaletteProxy *BoxGraphics_GetImagePaletteProxy(BoxGraphics *boxGraphics);

MonIconHelper *BoxGraphics_GetMonIconHelper(BoxGraphics *boxGraphics);

BoxView *BoxGraphics_GetBoxView(BoxGraphics *boxGraphics);

BoxPartyGraphics *BoxGraphics_GetPartyGraphics(BoxGraphics *boxGraphics);

BoxCursorGraphics *BoxGraphics_GetCursorGraphics(BoxGraphics *boxGraphics);

BoxItemIconGraphics *BoxGraphics_GetItemIconGraphics(BoxGraphics *boxGraphics);

BoxPopupGraphics *BoxGraphics_GetPopupGraphics(BoxGraphics *boxGraphics);

PokemonSpriteManager *BoxGraphics_GetMonSpriteManager(BoxGraphics *boxGraphics);

int BoxGraphics_GetCompareModeXOffset(BoxGraphics *boxGraphics);

void SpriteResourcesHeader_InitFromProxies(SpriteResourcesHeader *srHeader, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *plttProxy, NNSG2dCellDataBank *cellBank, NNSG2dCellAnimBankData *animBank, u32 priority);

Sprite *BoxGraphics_CreateSprite(SpriteList *spriteList, SpriteResourcesHeader *srHeader, u32 x, u32 y, u32 priority, NNS_G2D_VRAM_TYPE vramType);

void BoxGraphics_SetSpritePriority(Sprite *sprite, u32 priority);

void BoxGraphics_BlendPltt(const u16 *src, u16 *dest, u32 size, u16 target, u32 fraction);

const BoxApplicationManager *BoxGraphics_GetBoxAppMan(BoxGraphics *boxGraphics);

extern u32 sDeferredFreeCount;

static struct {
    BoxGraphicsDeferredFreeCallback callback;
    void *callbackParam;
    void *heapPtr;
} sDeferredFrees[32];

void BoxGraphics_ResetDeferredFrees(void);

void BoxGraphics_ProcessDeferredFrees(void);

void BoxGraphics_DeferFree(void *heapPtr, BoxGraphicsDeferredFreeCallback callback, void *callbackParam);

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

void BoxGraphics_DrawScene(SysTask *unused, void *param);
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
void BoxGraphics_InitBackground(BoxGraphics *boxGraphics, const BoxApplication *boxApp);
void BoxGraphics_LoadGraphics(BoxGraphics *boxGraphics, const BoxApplication *boxApp);
void BoxGraphics_Init3D(void);
void BoxGraphics_LoadSpriteGraphics(BoxGraphics *boxGraphics, const BoxApplication *unused);
int BoxGraphics_GetBoxMoveDirection(u32 param0, u32 param1);
void BoxGraphics_ResetDeferredFrees(void);
void BoxGraphics_ProcessDeferredFrees(void);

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

void BoxGraphics_InitBackground(BoxGraphics *boxGraphics, const BoxApplication *boxApp);

void BoxGraphics_LoadGraphics(BoxGraphics *boxGraphics, const BoxApplication *boxApp);

void BoxGraphics_Init3D(void);

void BoxGraphics_LoadSpriteGraphics(BoxGraphics *boxGraphics, const BoxApplication *unused);

int BoxGraphics_GetBoxMoveDirection(u32 sourceBoxID, u32 destBoxID)
{
    int distanceRight, distanceLeft;

    if (destBoxID > sourceBoxID) {
        distanceRight = destBoxID - sourceBoxID;
        distanceLeft = sourceBoxID + (MAX_PC_BOXES - destBoxID);
    } else {
        distanceRight = destBoxID + (MAX_PC_BOXES - sourceBoxID);
        distanceLeft = sourceBoxID - destBoxID;
    }

    return (distanceRight >= distanceLeft) ? -1 : 1;
}

SysTask *BoxGraphics_StartVBlankTask(SysTaskFunc callback, void *param, u32 priority)
{
    return SysTask_ExecuteOnVBlank(callback, param, priority);
}

NNSG2dImagePaletteProxy *BoxGraphics_GetImagePaletteProxy(BoxGraphics *boxGraphics)
{
    return &(boxGraphics->imagePaletteProxy);
}

MonIconHelper *BoxGraphics_GetMonIconHelper(BoxGraphics *boxGraphics)
{
    return &(boxGraphics->monIconHelper);
}

BoxView *BoxGraphics_GetBoxView(BoxGraphics *boxGraphics)
{
    return &(boxGraphics->box);
}

BoxPartyGraphics *BoxGraphics_GetPartyGraphics(BoxGraphics *boxGraphics)
{
    return &(boxGraphics->partyGraphics);
}

BoxCursorGraphics *BoxGraphics_GetCursorGraphics(BoxGraphics *boxGraphics)
{
    return &(boxGraphics->cursorGraphics);
}

BoxItemIconGraphics *BoxGraphics_GetItemIconGraphics(BoxGraphics *boxGraphics)
{
    return boxGraphics->itemIconGraphics;
}

BoxPopupGraphics *BoxGraphics_GetPopupGraphics(BoxGraphics *boxGraphics)
{
    return &(boxGraphics->popupGraphics);
}

PokemonSpriteManager *BoxGraphics_GetMonSpriteManager(BoxGraphics *boxGraphics)
{
    return boxGraphics->monSpriteManager;
}

int BoxGraphics_GetCompareModeXOffset(BoxGraphics *boxGraphics)
{
    if (BoxApp_GetBoxMode(boxGraphics->boxApp) != PC_MODE_COMPARE) {
        return 0;
    } else {
        return BOX_GRAPHICS_COMPARE_MODE_X_OFFSET;
    }
}

void SpriteResourcesHeader_InitFromProxies(SpriteResourcesHeader *srHeader, NNSG2dImageProxy *imageProxy, NNSG2dImagePaletteProxy *plttProxy, NNSG2dCellDataBank *cellBank, NNSG2dCellAnimBankData *animBank, u32 priority)
{
    srHeader->imageProxy = imageProxy;
    srHeader->paletteProxy = plttProxy;
    srHeader->cellBank = cellBank;
    srHeader->cellAnimBank = animBank;
    srHeader->priority = priority;
    srHeader->charData = NULL;
    srHeader->multiCellBank = NULL;
    srHeader->multiCellAnimBank = NULL;
    srHeader->isVRamTransfer = 0;
}

Sprite *BoxGraphics_CreateSprite(SpriteList *spriteList, SpriteResourcesHeader *srHeader, u32 x, u32 y, u32 priority, NNS_G2D_VRAM_TYPE vramType)
{
    SpriteListTemplate template;
    Sprite *sprite;

    template.list = spriteList;
    template.resourceData = srHeader;
    template.position.x = x * FX32_ONE;
    template.position.y = y * FX32_ONE;
    template.position.z = 0;
    template.priority = priority;
    template.vramType = vramType;
    template.heapID = HEAP_ID_BOX_GRAPHICS;

    OSIntrMode intrMode = OS_DisableInterrupts();

    sprite = SpriteList_Add(&template);
    OS_RestoreInterrupts(intrMode);

    if (sprite) {
        Sprite_SetAnimateFlag(sprite, 1);
        Sprite_SetAnimSpeed(sprite, FX32_ONE * (2 / 2));
    }

    return sprite;
}

void BoxGraphics_SetSpritePriority(Sprite *sprite, u32 priority)
{
    OSIntrMode mode = OS_DisableInterrupts();

    Sprite_SetPriority(sprite, priority);
    OS_RestoreInterrupts(mode);
}

void BoxGraphics_BlendPltt(const u16 *src, u16 *dest, u32 size, u16 target, u32 fraction)
{
    int r, g, b;
    int targetR, targetG, targetB;

    targetR = (target & 0x1f) << 8;
    targetG = ((target >> 5) & 0x1f) << 8;
    targetB = ((target >> 10) & 0x1f) << 8;

    while (size--) {
        r = ((*src) & 0x1f) << 8;
        g = (((*src) >> 5) & 0x1f) << 8;
        b = (((*src) >> 10) & 0x1f) << 8;

        r += (((targetR - r) / 16) * fraction);
        g += (((targetG - g) / 16) * fraction);
        b += (((targetB - b) / 16) * fraction);

        r = (r >> 8) & 0x1f;
        g = (g >> 8) & 0x1f;
        b = (b >> 8) & 0x1f;

        *dest = ((b << 10) | (g << 5) | r);

        src++;
        dest++;
    }
}

const BoxApplicationManager *BoxGraphics_GetBoxAppMan(BoxGraphics *boxGraphics)
{
    return boxGraphics->boxAppMan;
}

extern u32 sDeferredFreeCount;

static struct {
    BoxGraphicsDeferredFreeCallback callback;
    void *callbackParam;
    void *heapPtr;
} sDeferredFrees[32];

void BoxGraphics_ResetDeferredFrees(void)
{
    sDeferredFreeCount = 0;
}

void BoxGraphics_ProcessDeferredFrees(void);

void BoxGraphics_DeferFree(void *heapPtr, BoxGraphicsDeferredFreeCallback callback, void *callbackParam);

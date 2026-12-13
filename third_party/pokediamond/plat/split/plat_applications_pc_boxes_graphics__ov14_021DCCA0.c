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

void BoxGraphics_ScreenFadeBothToBlackLogIn(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGIN_sseq);
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_ALL, 0x6, 0xa);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 8, 1, HEAP_ID_BOX_GRAPHICS);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (IsScreenFadeDone()) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_ScreenFadeInReturnToBox(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_ALL, 0x6, 0xa);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_BOX_GRAPHICS);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (IsScreenFadeDone()) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_ScreenFadeOutToOtherApp(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_BOX_GRAPHICS);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (IsScreenFadeDone()) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_ChangeToNewBox(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case CHANGE_BOX_STATE_HIDE_SPRITES:
        BoxItemIconGraphics_HidePreviewIcon(boxGraphics->itemIconGraphics);
        header->state++;
    case CHANGE_BOX_STATE_WAIT_SPRITES_HIDDEN:
        if (BoxItemIconGraphics_IsPreviewIconHidden(boxGraphics->itemIconGraphics) == FALSE) {
            break;
        }

        header->state++;
    case CHANGE_BOX_STATE_SWITCH_BOX:
        int boxChangeDirection = BoxGraphics_GetBoxMoveDirection(boxGraphics->box.boxID, boxApp->customization.boxID);

        BoxView_Show(&boxGraphics->box, &boxApp->customization, boxChangeDirection, TRUE);
        BoxView_StartScroll(&boxGraphics->box, &boxApp->customization, boxChangeDirection);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        header->state++;
    case CHANGE_BOX_STATE_WAIT_SWITCH_DONE:
        if (BoxView_IsScrollDone(&boxGraphics->box) == 0) {
            break;
        }

        BoxItemIconGraphics_UpdatePreviewIcon(boxGraphics->itemIconGraphics);
        header->state++;
    case CHANGE_BOX_STATE_WAIT_SPRITES_SHOWN:
        if (BoxItemIconGraphics_IsPreviewUpdateDone(boxGraphics->itemIconGraphics) == 0) {
            break;
        }

        BoxGraphicsTaskHeader_Free(header);
        break;
    }
}

void BoxGraphics_MoveCursor(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        BoxCursorGraphics_StartMove(&(boxGraphics->cursorGraphics));
        BoxItemIconGraphics_UpdatePreviewIcon(boxGraphics->itemIconGraphics);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsMoveDone(&(boxGraphics->cursorGraphics))
            && BoxItemIconGraphics_IsPreviewUpdateDone(boxGraphics->itemIconGraphics)) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PreviewMon(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    if (BoxApp_GetBoxMode(boxApp) != PC_MODE_COMPARE) {
        switch (header->state) {
        case BOX_GRAPHICS_TASK_START:
            PCMonPreviewDisplay_Refresh(&(boxGraphics->previewDisplay));
            header->state++;
            break;
        case BOX_GRAPHICS_TASK_WAIT:
            if (PCMonPreviewDisplay_IsRefreshDone(&(boxGraphics->previewDisplay))) {
                BoxGraphicsTaskHeader_Free(header);
            }
            break;
        }
    } else {
        switch (header->state) {
        case BOX_GRAPHICS_TASK_START:
            BoxCompareGraphics_RefreshSelectedSlot(boxGraphics->compareGraphics);
            header->state++;
            break;
        case BOX_GRAPHICS_TASK_WAIT:
            if (BoxCompareGraphics_ReturnTrue(boxGraphics->compareGraphics)) {
                BoxGraphicsTaskHeader_Free(header);
            }
            break;
        }
    }
}

void BoxGraphics_UpdateMarkingsIcon(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    if (BoxApp_GetPreviewMonSource(boxApp) == PREVIEW_MON_IN_CURSOR) {
        BoxCursorGraphics_UpdateMarkingsIcon(&boxGraphics->cursorGraphics);
    } else {
        switch (BoxApp_GetCursorLocation(boxApp)) {
        case CURSOR_IN_BOX:
            BoxView_UpdateMarkingsIcon(&boxGraphics->box);
            break;
        case CURSOR_IN_PARTY:
            BoxPartyGraphics_UpdateMarkingsIcon(&boxGraphics->partyGraphics);
            break;
        }
    }

    PCMonPreviewDisplay_UpdateMarkings(&boxGraphics->previewDisplay);
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_ClearMonPreview(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    PCMonPreviewDisplay_Clear(&(boxGraphics->previewDisplay));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_PickUpMonIntoCursor(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartPickUpAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsPickUpAnimationDone(&(boxGraphics->cursorGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlaceMonDownFromCursor(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartPlaceDownAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsPlaceDownAnimationDone(&(boxGraphics->cursorGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayShiftMonAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartShiftAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsShiftAnimationDone(&(boxGraphics->cursorGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_StoreMonFromCursor(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_OnMonStoredFromCursor(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_FREE:
        BoxGraphicsTaskHeader_Free(header);
        break;
    }
}

void BoxGraphics_StoreMonFromParty(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case STORE_MON_FROM_PARTY_STATE_START:
        BoxPartyGraphics_StoreMon(&(boxGraphics->partyGraphics));
        header->state++;
        break;
    case STORE_MON_FROM_PARTY_STATE_ADJUST:
        BoxPartyGraphics_ShiftIconsUp(&(boxGraphics->partyGraphics));
        header->state++;
        break;
    case STORE_MON_FROM_PARTY_STATE_WAIT_ADJUST_DONE:
        if (BoxPartyGraphics_HasFinishedAnimating2(&(boxGraphics->partyGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayReleaseCursorMonAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartReleaseAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsReleaseAnimationDone(&(boxGraphics->cursorGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayReleaseBoxMonAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxView_StartReleaseMonAnimation(&(boxGraphics->box), BoxApp_GetCursorBoxPosition(boxApp));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxView_IsReleaseMonAnimationDone(&(boxGraphics->box))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayReleasePartyMonAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxPartyGraphics_StartReleaseMonAnimation(&(boxGraphics->partyGraphics), BoxApp_GetCursorPartyPosition(boxApp));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPartyGraphics_IsReleaseMonAnimationDone(&(boxGraphics->partyGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_DisplayItemInfo(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxPopupGraphics_OpenItemInfo(&(boxGraphics->popupGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPopupGraphics_IsAnimDone2(&(boxGraphics->popupGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_CloseItemInfo(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxPopupGraphics_CloseItemInfo(&(boxGraphics->popupGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPopupGraphics_IsItemInfoClosed(&(boxGraphics->popupGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayTakeItemAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartTakeItemAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsAnimationDone3(&(boxGraphics->cursorGraphics))) {
            PCMonPreviewDisplay_UpdateHeldItem(&(boxGraphics->previewDisplay));
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayGiveItemAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartGiveItemAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsAnimationDone4(&(boxGraphics->cursorGraphics))) {
            PCMonPreviewDisplay_UpdateHeldItem(&(boxGraphics->previewDisplay));
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlaySwitchItemAnimation(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartSwitchItemAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsAnimationDone5(&(boxGraphics->cursorGraphics))) {
            PCMonPreviewDisplay_UpdateHeldItem(&(boxGraphics->previewDisplay));
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_UpdateHeldItemIcon(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;
    u32 item = BoxApp_GetPreviewedMonHeldItem(boxApp);

    if (BoxApp_GetPreviewMonSource(boxApp) == PREVIEW_MON_IN_CURSOR) {
        BoxCursorGraphics_UpdateHeldItemIcon(&boxGraphics->cursorGraphics, item);
    } else {
        switch (BoxApp_GetCursorLocation(boxApp)) {
        case CURSOR_IN_PARTY:
            BoxPartyGraphics_UpdateHeldItemIcon(&boxGraphics->partyGraphics, BoxApp_GetCursorPartyPosition(boxApp), item);
            break;
        case CURSOR_IN_BOX:
            BoxView_UpdateHeldItemIcon(&boxGraphics->box, BoxApp_GetCursorBoxPosition(boxApp), item);
            break;
        }
    }

    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_ItemShrinkToNothing(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_ShowReachingPose(&boxGraphics->cursorGraphics);
        BoxItemIconGraphics_StartShrinkItem(boxGraphics->itemIconGraphics);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxItemIconGraphics_IsShrinkItemDone(boxGraphics->itemIconGraphics)) {
            BoxCursorGraphics_ClearHeldItem(&boxGraphics->cursorGraphics);
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_DisplayBoxMessage(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxMenuGraphics_ShowMessage(&(boxGraphics->menuGraphics), BoxApp_GetBoxMessageID(boxApp));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_ShowMenu(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxMenuGraphics_ShowMessage(&(boxGraphics->menuGraphics), BoxApp_GetBoxMessageID(boxApp));
    BoxMenuGraphics_ShowMenu(&(boxGraphics->menuGraphics), &(boxApp->boxMenu));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_CloseMessageBox(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;

    BoxMenuGraphics_CloseMessageBox(&(boxGraphics->menuGraphics));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_CloseMenu(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;

    BoxMenuGraphics_CloseMenu(&(boxGraphics->menuGraphics));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_UpdateMenuCursor(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    Sound_PlayEffect(SE_CONFIRM_sseq_3);
    BoxMenuGraphics_DrawMenuCursor(&(boxGraphics->menuGraphics), &(boxApp->boxMenu));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_UpdateMenuMarkings(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
    BoxMenuGraphics_UpdateMarkings(&(boxGraphics->menuGraphics), &(boxApp->boxMenu));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_ShowBoxSelectionPopup(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxPopupGraphics_OpenBoxSelection(&(boxGraphics->popupGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPopupGraphics_IsBoxSelectionOpen(&(boxGraphics->popupGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
    }
}

void BoxGraphics_ScrollBoxSelectionPopup(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BoxPopupGraphics_ScrollBoxSelection(&(boxGraphics->popupGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_FREE:
        BoxGraphicsTaskHeader_Free(header);
    }
}

void BoxGraphics_CloseBoxSelectionPopup(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxPopupGraphics_CloseBoxSelection(&(boxGraphics->popupGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPopupGraphics_IsBoxSelectionOpen2(&(boxGraphics->popupGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
    }
}

void BoxGraphics_TransitionWallpaper(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxView_StartWallpaperChange(&(boxGraphics->box));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxView_IsWallpaperChangeDone(&(boxGraphics->box))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PressBoxButton(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case PRESS_BOX_BUTTON_STATE_START:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        BoxCursorGraphics_StartButtonPressAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case PRESS_BOX_BUTTON_STATE_WAIT_ANIM:
        if (BoxCursorGraphics_IsAnimationDone2(&(boxGraphics->cursorGraphics))) {
            switch (BoxApp_GetCursorLocation(boxApp)) {
            case CURSOR_ON_PARTY_BUTTON:
                BoxButtonsGraphics_SetPressedButton(&(boxGraphics->buttonsGraphics), BOX_BUTTONS_ANIM_PARTY_PRESSED);
                break;
            case CURSOR_ON_CLOSE_BUTTON:
                BoxButtonsGraphics_SetPressedButton(&(boxGraphics->buttonsGraphics), BOX_BUTTONS_ANIM_CLOSE_PRESSED);
                break;
            }

            header->frameCounter = 0;
            header->state++;
        }
        break;
    case PRESS_BOX_BUTTON_STATE_HOLD:
        if (++(header->frameCounter) >= 6) {
            BoxCursorGraphics_StartReturnToRestAnimation(&(boxGraphics->cursorGraphics));
            BoxButtonsGraphics_SetPressedButton(&(boxGraphics->buttonsGraphics), BOX_BUTTONS_ANIM_NONE_PRESSED);
            header->state++;
        }
        break;
    case PRESS_BOX_BUTTON_STATE_WAIT_RETURN:
        if (BoxCursorGraphics_IsReturnToRestAnimationDone(&(boxGraphics->cursorGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_OpenPartyPopup(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        Sound_PlayEffect(SEQ_SE_DP_OPEN7_sseq);
        BoxCursorGraphics_RaisePriority(&(boxGraphics->cursorGraphics));
        BoxPartyGraphics_Open(&(boxGraphics->partyGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPartyGraphics_HasFinishedAnimating(&(boxGraphics->partyGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_ClosePartyPopup(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case CLOSE_PARTY_POPUP_STATE_HIDE_SPRITES:
        BoxItemIconGraphics_HidePreviewIcon(boxGraphics->itemIconGraphics);
        header->state++;
    case CLOSE_PARTY_POPUP_STATE_WAIT_SPRITES_HIDDEN:
        if (BoxItemIconGraphics_IsPreviewIconHidden(boxGraphics->itemIconGraphics) == 0) {
            break;
        }

        header->state++;
    case CLOSE_PARTY_POPUP_STATE_CLOSE:
        Sound_PlayEffect(SEQ_SE_DP_CLOSE7_sseq);
        BoxPartyGraphics_Close(&(boxGraphics->partyGraphics));
        header->state++;
        break;
    case CLOSE_PARTY_POPUP_STATE_WAIT_CLOSE_DONE:
        if (BoxPartyGraphics_IsClosed(&(boxGraphics->partyGraphics))) {
            BoxCursorGraphics_RestorePriority(&(boxGraphics->cursorGraphics));
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_PlayAdjustPartyAnimation(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxPartyGraphics_ShiftIconsUp(&(boxGraphics->partyGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPartyGraphics_HasFinishedAnimating2(&(boxGraphics->partyGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_FinishAdjustPartyAnimation(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        if (BoxApp_GetCursorLocation(boxApp) == CURSOR_IN_PARTY) {
            BoxPartyGraphics_GlideIconToLastSlot(&boxGraphics->partyGraphics);
            header->state++;
            break;
        }

        BoxGraphicsTaskHeader_Free(header);
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxPartyGraphics_HasFinishedAnimating3(&boxGraphics->partyGraphics)) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_SetMonMarkingsTransparency(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxView_UpdateMarkingsTransparency(&boxGraphics->box);
    BoxPartyGraphics_UpdateMarkingsTransparency(&boxGraphics->partyGraphics);
    BoxCursorGraphics_UpdateHeldMonTransparency(&boxGraphics->cursorGraphics);
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_OpenOrCloseSelectedDial(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case DIAL_STATE_START:
        BoxDialGraphics_SwitchDial(boxGraphics->dialGraphics);
        header->state++;
        break;
    case DIAL_STATE_WAIT_TOGGLE_DONE:
        if (BoxDialGraphics_IsSwitchDone(boxGraphics->dialGraphics)) {
            if (boxApp->dialHelper.selectedDial == DIALS_NONE) {
                BoxGraphicsTaskHeader_Free(header);
            } else {
                BoxDialGraphics_PopulateDial(boxGraphics->dialGraphics);
                header->state++;
            }
        }
        break;
    case DIAL_STATE_WAIT_SELECT_DONE:
        if (BoxDialGraphics_IsPopulateDone(boxGraphics->dialGraphics)) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_UpdateSelectedDial(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxDialGraphics_RotateDial(boxGraphics->dialGraphics);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxDialGraphics_IsRotateDone(boxGraphics->dialGraphics)) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_UpdateMarkingsTouchButton(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxDialGraphics_UpdateMarkingButtons(boxGraphics->dialGraphics);
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_UpdateCursorPalette(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxCursorGraphics_UpdateFastModePalette(&(boxGraphics->cursorGraphics));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_StartDrawMultiSelect(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxGraphics_OpenMultiSelectCursor(&(boxGraphics->cursorGraphics));
    BoxView_ApplyMultiSelectMonShading(&(boxGraphics->box));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_ClearMultiSelectShading(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxView_ClearMultiSelectShading(&(boxGraphics->box));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_ApplyMultiSelectMonShading(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxView_ApplyMultiSelectMonShading(&(boxGraphics->box));
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_PickUpMultiSelectedMonsIntoCursor(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCursorGraphics_StartPickUpAnimation(&(boxGraphics->cursorGraphics));
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCursorGraphics_IsPickUpAnimationDone(&(boxGraphics->cursorGraphics))) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_SetCompareSlotTab(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxCompareGraphics_UpdateSlotTabs(boxGraphics->compareGraphics, 0);
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_SwitchCompareSlotTab(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    BoxCompareGraphics_UpdateSlotTabs(boxGraphics->compareGraphics, 1);
    BoxGraphicsTaskHeader_Free(header);
}

void BoxGraphics_TransitionCompareMode(SysTask *unused, void *param)
{
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    BoxGraphics *boxGraphics = header->boxGraphics;
    const BoxApplication *boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        BoxCompareGraphics_StartPageChange(boxGraphics->compareGraphics);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (BoxCompareGraphics_IsPageChangeDone(boxGraphics->compareGraphics)) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_ScreenFadeBothToBlackLogOff(SysTask *unused, void *param)
{
    BoxGraphics *boxGraphics;
    const BoxApplication *boxApp;
    BoxGraphicsTaskHeader *header = (BoxGraphicsTaskHeader *)param;
    boxGraphics = header->boxGraphics;
    boxApp = boxGraphics->boxApp;

    switch (header->state) {
    case BOX_GRAPHICS_TASK_START:
        Sound_PlayEffect(SEQ_SE_DP_PC_LOGOFF_sseq);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_BOX_GRAPHICS);
        header->state++;
        break;
    case BOX_GRAPHICS_TASK_WAIT:
        if (IsScreenFadeDone()) {
            BoxGraphicsTaskHeader_Free(header);
        }
        break;
    }
}

void BoxGraphics_InitBackground(BoxGraphics *boxGraphics, const BoxApplication *boxApp);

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

#include "applications/pc_boxes/application_manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/items.h"
#include "constants/species.h"
#include "constants/string.h"

#include "struct_defs/chatot_cry.h"

#include "applications/bag/application.h"
#include "applications/naming_screen.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/dial.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/menu.h"
#include "applications/pokemon_summary_screen/main.h"
#include "global/utility.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "bag_context.h"
#include "chatot_cry.h"
#include "dexmode_checker.h"
#include "enums.h"
#include "game_options.h"
#include "game_overlay.h"
#include "heap.h"
#include "inlines.h"
#include "item.h"
#include "message.h"
#include "overlay_manager.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "ribbon_save_data.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"

#include "constdata/const_020F410C.h"
#include "res/text/bank/box_messages.h"

FS_EXTERN_OVERLAY(bag);

extern const TouchScreenHitTable sMainPcButtons[];

extern const TouchScreenHitTable sComparePokemonButtons[];

extern const TouchScreenHitTable sPokemonMarkingsButtons[];

extern const u16 sReleaseBlockingMoves[NUM_RELEASE_BLOCKING_MOVES];

typedef int (*CursorLocationInputHandler)(BoxApplicationManager *);
typedef void (*BoxApplicationAction)(BoxApplicationManager *, u32 *);

void BoxAppMan_RegisterCursorLocationInputHandler(BoxApplicationManager *boxAppMan, CursorLocationInputHandler cursorLocationInputHandler);
void BoxAppMan_RegisterBoxApplicationAction(BoxApplicationManager *boxAppMan, BoxApplicationAction boxApplicationAction);
void BoxAppMan_ClearBoxApplicationAction(BoxApplicationManager *boxAppMan);
CursorLocationInputHandler BoxAppMan_GetCursorLocationInputHandler(BoxApplicationManager *boxAppMan);
void BoxAppMan_FlagRecordBoxUseInJournal(BoxApplicationManager *boxAppMan);
void BoxAppMan_LogInAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_ReturnToBoxFadeAction(BoxApplicationManager *boxAppMan, u32 *state);
static inline BOOL BoxAppMan_TryHandleMainTouchScreenButton(BoxApplicationManager *boxAppMan);
int BoxAppMan_CursorInBoxInputHandler(BoxApplicationManager *boxAppMan);
BOOL BoxAppMan_IsPreviewedMonHoldingMailOrHasBallCapsule(BoxApplicationManager *boxAppMan, int *destMessageID);
int BoxAppMan_CursorInPartyInputHandler(BoxApplicationManager *boxAppMan);
int BoxAppMan_CursorOnHeaderInputHandler(BoxApplicationManager *boxAppMan);
int BoxAppMan_CursorOnCloseInputHandler(BoxApplicationManager *boxAppMan);
int BoxAppMan_CursorOnPartyButtonInputHandler(BoxApplicationManager *boxAppMan);
void BoxAppMan_InitSummary(BoxApplicationManager *boxAppMan);
int BoxAppMan_LogOffScreenFade(BoxApplicationManager *boxAppMan);
void BoxAppMan_CloseBoxAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_ContinueBoxOperationsAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MonCursorMenuAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MonItemMenuAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_BoxHeaderMenuAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_BoxJumpAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_WallpaperMenu(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MarkAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MultiSelectAction(BoxApplicationManager *boxAppMan, u32 *state);
BOOL BoxApp_IsBoxUnderSelectedMonsEmpty(const BoxApplication *boxApp);
void BoxAppMan_PickUpMonAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_PlaceMonAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_ShiftMonAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_WithdrawMonAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_StoreMonAction(BoxApplicationManager *boxAppMan, u32 *state);
BOOL BoxAppMan_OnLastAliveMon(BoxApplicationManager *boxAppMan);
BOOL BoxAppMan_CheckReleaseMonValid(BoxApplicationManager *boxAppMan, int *destBoxMessageID);
void BoxAppMan_ReleaseMonAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_CheckShouldMonReturn(BoxApplicationManager *boxAppMan);
void CheckLastMonWithReleaseBlockingMove(SysTask *task, void *releaseMon);
BOOL BoxPokemon_HasMove(BoxPokemon *boxMon, u16 move);
void BoxAppMan_RenameBoxAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_OpenSummaryAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxApp_SetCursorPosToSummaryMonPos(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
void BoxAppMan_GiveItemFromBagAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MonItemHeldAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_PutAwayItemAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_DisplayItemInfoAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxSelectorPopup_Init(BoxApplicationManager *boxAppMan, u32 boxID, u32 boxMessageID);
void BoxSelectorPopup_Reset(BoxApplicationManager *boxAppMan);
BOOL BoxAppMan_TrySelectBoxFromPopup(BoxApplicationManager *boxAppMan);
void BoxAppMan_ChangeToNewBoxAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_TouchScreenBoxJump(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MarkingsFilterAction(BoxApplicationManager *boxAppMan, u32 *state);
BOOL BoxAppMan_TryPressMarkingsButton(BoxApplicationManager *boxAppMan);
void BoxApp_BoxTouchScreenMarkingsButtonHandler(u32 buttonIndex, enum TouchScreenButtonState buttonTouchState, void *context);
void BoxAppMan_Load(BoxApplicationManager *boxAppMan, PokemonStorageSession *pokemonStorageSession);
void BoxAppMan_Free(BoxApplicationManager *boxAppMan);
void BoxSettings_Init(BoxSettings *boxSettings, enum BoxMode boxMode);
void BoxAppMan_InitCursor(BoxApplicationManager *boxAppMan);
void BoxMonSelection_Init(BoxMonSelection *selection);
void BoxMonSelection_Free(BoxMonSelection *selection);
void PCBoxes_InitCustomization(PCBoxes *pcBoxes, BoxCustomization *customization);
void Customization_Free(BoxCustomization *customization);
void PCMonPreview_Init(PCMonPreview *preview);
void PCMonPreview_Free(PCMonPreview *preview);
void PCCompareHelper_Init(CompareModeHelper *compareHelper);
void PCCompareHelper_Free(CompareModeHelper *compareHelper);
void BoxDialHelper_Init(BoxDialHelper *dialHelper);
void PCBoxes_LoadCustomization(const PCBoxes *pcBoxes, BoxCustomization *customization);
void BoxApp_LoadWallpaper(BoxApplication *boxApp, PCBoxes *pcBoxes);
BOOL BoxAppMan_TryMoveCursorFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan);
BOOL BoxApp_TryMoveCursor(BoxApplication *boxApp, int colChange, int rowChange);
enum CursorMovementState BoxAppMan_TryMoveSelectionFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan);
enum CursorMovementState BoxApp_TryMoveSelection(BoxApplication *boxApp, int colChange, int rowChange);
void BoxAppMan_MoveCursorToParty(BoxApplicationManager *boxAppMan);
void BoxAppMan_ReturnCursorToBox(BoxApplicationManager *boxAppMan);
void BoxAppMan_TryPreviewCursorMon(BoxApplicationManager *boxAppMan);
BOOL BoxAppMan_TryPressTouchScreenButton(BoxApplicationManager *boxAppMan);
void BoxAppMan_BoxTouchScreenButtonHandler(u32 buttonIndex, enum TouchScreenButtonState buttonTouchState, void *context);
void BoxApp_SetBoxMessage(BoxApplication *boxApp, u32 boxMessageID);
void BoxApp_SetCursorBoxLocation(BoxApplication *boxApp, u32 col, u32 row);
void BoxAppMan_PickUpMon(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
void BoxAppMan_PickUpMultiSelectedMons(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
void BoxAppMan_ResetMultiSelectLocation(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
void BoxAppMan_SetMultiSelectionEndLocation(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
void BoxAppMan_PutDownCursorMon(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
void BoxAppMan_PutDownSelectedMons(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
void BoxAppMan_SwapMonInCursor(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
BOOL BoxAppMan_TryStoreCursorMonInBox(BoxApplicationManager *boxAppMan, u32 boxID);
BOOL BoxAppMan_TryStoreSelectedMonInBox(BoxApplicationManager *boxAppMan, u32 boxID);
void BoxAppMan_RemoveCursorMon(BoxApplicationManager *boxAppMan);
void BoxAppMan_RemoveMonUnderCursor(BoxApplicationManager *boxAppMan);
void BoxApp_PreviewBoxMon(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);
void BoxApp_LoadBoxMonIntoPreview(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);
void BoxApp_LoadBoxMonIntoComparison(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);
void BoxApp_ToggleCompareMonSlot(BoxApplication *boxApp);
void BoxApp_NextCompareMode(BoxApplication *boxApp);
void BoxApp_SetCompareButtonPressed(BoxApplication *boxApp, BOOL pressed);
void BoxApp_SetPreviewedBoxMon(BoxApplication *boxApp, BoxPokemon *boxMon);
void BoxApp_UpdatePreviewMonMarkings(BoxApplication *boxApp);
void BoxApp_GiveItemToSelectedMon(BoxApplication *boxApp, u16 item, BoxApplicationManager *boxAppMan);
void BoxApp_LoadRightBoxCustomization(BoxApplication *boxApp);
void BoxApp_LoadLeftBoxCustomization(BoxApplication *boxApp);
void BoxApp_LoadCustomizationsFor(BoxApplication *boxApp, u32 boxID);
void BoxApp_SetBoxSelectionBoxID(BoxApplication *boxApp, u32 boxID);
void BoxApp_PickUpHeldItem(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
void BoxApp_RemoveCursorItem(BoxApplication *boxApp);
void BoxApp_GiveItemFromCursor(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
void BoxApp_SwapMonAndCursorItems(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
void BoxApp_SetDialSelected(BoxApplication *boxApp, enum DialID dialID);
void BoxApp_SetDialOffset(BoxApplication *boxApp, u32 offset);
void BoxApp_SetMarkingsButtonsScrollOffset(BoxApplication *boxApp, u32 offset);
void BoxApp_SetDialScrollDelta(BoxApplication *boxApp, int amount);
void BoxApp_SetMonSpriteTransparencyMask(BoxApplication *boxApp, u32 mask);
void BoxApp_ToggleCursorFastMode(BoxApplication *boxApp);
u32 BoxApp_GetPreviewedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest);
u32 BoxApp_GetPreviewedOrSelectedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest);

BOOL BoxAppMan_Init(ApplicationManager *appMan, int *unused);

BOOL BoxAppMan_Main(ApplicationManager *appMan, int *unused);

BOOL BoxAppMan_Exit(ApplicationManager *appMan, int *unused);

void BoxAppMan_RegisterCursorLocationInputHandler(BoxApplicationManager *boxAppMan, CursorLocationInputHandler cursorLocationInputHandler);

void BoxAppMan_RegisterBoxApplicationAction(BoxApplicationManager *boxAppMan, BoxApplicationAction boxApplicationAction);

void BoxAppMan_ClearBoxApplicationAction(BoxApplicationManager *boxAppMan);

CursorLocationInputHandler BoxAppMan_GetCursorLocationInputHandler(BoxApplicationManager *boxAppMan);

void BoxAppMan_FlagRecordBoxUseInJournal(BoxApplicationManager *boxAppMan);

void BoxAppMan_LogInAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_ReturnToBoxFadeAction(BoxApplicationManager *boxAppMan, u32 *state);

static inline void BoxAppMan_PreviewCompareMon(BoxApplicationManager *boxAppMan)
{
    BoxApp_ToggleCompareMonSlot(&boxAppMan->boxApp);
    BoxApp_PreviewBoxMon(&boxAppMan->boxApp, boxAppMan->boxApp.cursor.mon, boxAppMan);
    BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_SwitchCompareSlotTab);
    BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_PreviewMon);
}

static inline BOOL BoxAppMan_TryHandleMainTouchScreenButton(BoxApplicationManager *boxAppMan)
{
    if (BoxAppMan_TryPressTouchScreenButton(boxAppMan)) {
        if (BoxApp_GetBoxMode(&boxAppMan->boxApp) != PC_MODE_COMPARE) {
            switch (boxAppMan->touchScreenButtonPressed) {
            case MAIN_PC_LEFT_BUTTON_ID:
                BoxAppMan_RegisterBoxApplicationAction(boxAppMan, BoxAppMan_TouchScreenBoxJump);
                break;
            case MAIN_PC_RIGHT_BUTTON_ID:
                if (BoxApp_GetBoxMode(&boxAppMan->boxApp) != PC_MODE_MOVE_ITEMS) {
                    BoxAppMan_RegisterBoxApplicationAction(boxAppMan, BoxAppMan_MarkingsFilterAction);
                } else {
                    Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);
                }
                break;
            }
        } else {
            switch (boxAppMan->touchScreenButtonPressed) {
            case MAIN_PC_LEFT_BUTTON_ID:
                if (BoxApp_GetCompareMonSlot(&boxAppMan->boxApp) == 0 && BoxApp_IsMonUnderCursor(&boxAppMan->boxApp) == TRUE) {
                    Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                    BoxAppMan_PreviewCompareMon(boxAppMan);
                    return TRUE;
                } else {
                    Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);
                }
                break;
            case MAIN_PC_RIGHT_BUTTON_ID:
                if (BoxApp_GetCompareMonSlot(&boxAppMan->boxApp) == 1 && BoxApp_IsMonUnderCursor(&boxAppMan->boxApp) == TRUE) {
                    Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                    BoxAppMan_PreviewCompareMon(boxAppMan);
                    return TRUE;
                } else {
                    Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);
                }
                break;
            case COMPARE_MON_PC_BUTTON_ID:
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                BoxApp_NextCompareMode(&boxAppMan->boxApp);
                BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_TransitionCompareMode);
                return TRUE;
            }
        }
    }

    return FALSE;
}

int BoxAppMan_CursorInBoxInputHandler(BoxApplicationManager *boxAppMan);

BOOL BoxAppMan_IsPreviewedMonHoldingMailOrHasBallCapsule(BoxApplicationManager *boxAppMan, int *destMessageID);

int BoxAppMan_CursorInPartyInputHandler(BoxApplicationManager *boxAppMan);

int BoxAppMan_CursorOnHeaderInputHandler(BoxApplicationManager *boxAppMan);

int BoxAppMan_CursorOnCloseInputHandler(BoxApplicationManager *boxAppMan);

int BoxAppMan_CursorOnPartyButtonInputHandler(BoxApplicationManager *boxAppMan);

void BoxAppMan_InitSummary(BoxApplicationManager *boxAppMan);

int BoxAppMan_LogOffScreenFade(BoxApplicationManager *boxAppMan);

void BoxAppMan_CloseBoxAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_ContinueBoxOperationsAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_MonCursorMenuAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_MonItemMenuAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_BoxHeaderMenuAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_BoxJumpAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_WallpaperMenu(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_MarkAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_MultiSelectAction(BoxApplicationManager *boxAppMan, u32 *state);

BOOL BoxApp_IsBoxUnderSelectedMonsEmpty(const BoxApplication *boxApp);

void BoxAppMan_PickUpMonAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_PlaceMonAction(BoxApplicationManager *boxAppMan, u32 *state);

BOOL BoxAppMan_CheckLastAliveMonReason(BoxApplicationManager *boxAppMan, u32 *destMessageID);

void BoxAppMan_ShiftMonAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_WithdrawMonAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_StoreMonAction(BoxApplicationManager *boxAppMan, u32 *state);

BOOL BoxAppMan_OnLastAliveMon(BoxApplicationManager *boxAppMan);

BOOL BoxAppMan_CheckReleaseMonValid(BoxApplicationManager *boxAppMan, int *destBoxMessageID);

void BoxAppMan_ReleaseMonAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_CheckShouldMonReturn(BoxApplicationManager *boxAppMan);

void CheckLastMonWithReleaseBlockingMove(SysTask *task, void *releaseMonParam);

BOOL BoxPokemon_HasMove(BoxPokemon *boxMon, u16 move);

BOOL BoxAppMan_HasCheckedCanReleaseMon(const BoxApplicationManager *boxAppMan);

BOOL BoxAppMan_CanReleaseMon(const BoxApplicationManager *boxAppMan);

void BoxAppMan_RenameBoxAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_OpenSummaryAction(BoxApplicationManager *boxAppMan, u32 *openSummaryState);

void BoxApp_SetCursorPosToSummaryMonPos(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);

void BoxAppMan_GiveItemFromBagAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_MonItemHeldAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_PutAwayItemAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_DisplayItemInfoAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxSelectorPopup_Init(BoxApplicationManager *boxAppMan, u32 boxID, u32 boxMessageID);

void BoxSelectorPopup_Reset(BoxApplicationManager *boxAppMan);

BOOL BoxAppMan_TrySelectBoxFromPopup(BoxApplicationManager *boxAppMan);

void BoxAppMan_ChangeToNewBoxAction(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_TouchScreenBoxJump(BoxApplicationManager *boxAppMan, u32 *state);

void BoxAppMan_MarkingsFilterAction(BoxApplicationManager *boxAppMan, u32 *state);

BOOL BoxAppMan_TryPressMarkingsButton(BoxApplicationManager *boxAppMan);

void BoxApp_BoxTouchScreenMarkingsButtonHandler(u32 buttonIndex, enum TouchScreenButtonState buttonTouchState, void *context);

void BoxAppMan_Load(BoxApplicationManager *boxAppMan, PokemonStorageSession *pokemonStorageSession);

void BoxAppMan_Free(BoxApplicationManager *boxAppMan);

void BoxSettings_Init(BoxSettings *boxSettings, enum BoxMode boxMode);

void BoxAppMan_InitCursor(BoxApplicationManager *boxAppMan);

void BoxMonSelection_Init(BoxMonSelection *selection);

void BoxMonSelection_Free(BoxMonSelection *selection);

void PCBoxes_InitCustomization(PCBoxes *pcBoxes, BoxCustomization *customization);

void Customization_Free(BoxCustomization *customization);

void PCMonPreview_Init(PCMonPreview *preview);

void PCMonPreview_Free(PCMonPreview *preview);

void PCCompareHelper_Init(CompareModeHelper *compareHelper);

void PCCompareHelper_Free(CompareModeHelper *compareHelper);

void BoxDialHelper_Init(BoxDialHelper *dialHelper);

void PCBoxes_LoadCustomization(const PCBoxes *pcBoxes, BoxCustomization *customization);

void BoxApp_LoadWallpaper(BoxApplication *boxApp, PCBoxes *pcBoxes);

BOOL BoxAppMan_TryMoveCursorFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan);

BOOL BoxApp_TryMoveCursor(BoxApplication *boxApp, int colChange, int rowChange);

enum CursorMovementState BoxAppMan_TryMoveSelectionFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan);

enum CursorMovementState BoxApp_TryMoveSelection(BoxApplication *boxApp, int colChange, int rowChange);

void BoxAppMan_MoveCursorToParty(BoxApplicationManager *boxAppMan);

void BoxAppMan_ReturnCursorToBox(BoxApplicationManager *boxAppMan);

void BoxAppMan_TryPreviewCursorMon(BoxApplicationManager *boxAppMan);

BOOL BoxAppMan_TryPressTouchScreenButton(BoxApplicationManager *boxAppMan);

void BoxAppMan_BoxTouchScreenButtonHandler(u32 buttonIndex, enum TouchScreenButtonState buttonTouchState, void *context);

void BoxApp_SetBoxMessage(BoxApplication *boxApp, u32 boxMessageID);

void BoxApp_SetCursorBoxLocation(BoxApplication *boxApp, u32 col, u32 row);

void BoxAppMan_PickUpMon(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

void BoxAppMan_PickUpMultiSelectedMons(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

void BoxAppMan_ResetMultiSelectLocation(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

void BoxAppMan_SetMultiSelectionEndLocation(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

void BoxAppMan_PutDownCursorMon(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

void BoxAppMan_PutDownSelectedMons(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

void BoxAppMan_SwapMonInCursor(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);

BOOL BoxAppMan_TryStoreCursorMonInBox(BoxApplicationManager *boxAppMan, u32 boxID);

BOOL BoxAppMan_TryStoreSelectedMonInBox(BoxApplicationManager *boxAppMan, u32 boxID);

void BoxAppMan_RemoveCursorMon(BoxApplicationManager *boxAppMan);

void BoxAppMan_RemoveMonUnderCursor(BoxApplicationManager *boxAppMan);

void BoxApp_PreviewBoxMon(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);

void BoxApp_LoadBoxMonIntoPreview(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);

void BoxApp_LoadBoxMonIntoComparison(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);

void BoxApp_ToggleCompareMonSlot(BoxApplication *boxApp);

void BoxApp_NextCompareMode(BoxApplication *boxApp);

void BoxApp_SetCompareButtonPressed(BoxApplication *boxApp, BOOL pressed);

void BoxApp_SetPreviewedBoxMon(BoxApplication *boxApp, BoxPokemon *boxMon);

void BoxApp_UpdatePreviewMonMarkings(BoxApplication *boxApp);

void BoxApp_GiveItemToSelectedMon(BoxApplication *boxApp, u16 item, BoxApplicationManager *boxAppMan);

void BoxApp_LoadRightBoxCustomization(BoxApplication *boxApp)
{
    BoxCustomization *customization = &boxApp->customization;

    if (++(customization->boxID) >= MAX_PC_BOXES) {
        customization->boxID = 0;
    }

    PCBoxes_LoadCustomization(boxApp->pcBoxes, customization);
}

void BoxApp_LoadLeftBoxCustomization(BoxApplication *boxApp)
{
    BoxCustomization *customization = &boxApp->customization;

    if (customization->boxID) {
        customization->boxID--;
    } else {
        customization->boxID = MAX_PC_BOXES - 1;
    }

    PCBoxes_LoadCustomization(boxApp->pcBoxes, customization);
}

void BoxApp_LoadCustomizationsFor(BoxApplication *boxApp, u32 boxID)
{
    BoxCustomization *customization = &boxApp->customization;

    customization->boxID = boxID;
    PCBoxes_LoadCustomization(boxApp->pcBoxes, customization);
}

void BoxApp_SetBoxSelectionBoxID(BoxApplication *boxApp, u32 boxID)
{
    boxApp->boxSelectionBoxID = boxID;
}

void BoxApp_PickUpHeldItem(BoxApplication *boxApp, BoxApplicationManager *boxAppMan)
{
    PCMonPreview *preview = &boxApp->pcMonPreview;
    u16 itemNone = ITEM_NONE;

    boxApp->cursorItem = preview->heldItem;

    MessageLoader_GetString(boxAppMan->boxMessagesLoader, BoxText_NoItem, preview->heldItemName);
    BoxApp_GiveItemToSelectedMon(boxApp, itemNone, boxAppMan);
}

void BoxApp_RemoveCursorItem(BoxApplication *boxApp)
{
    boxApp->cursorItem = ITEM_NONE;
}

void BoxApp_GiveItemFromCursor(BoxApplication *boxApp, BoxApplicationManager *boxAppMan)
{
    u16 item = boxApp->cursorItem;
    boxApp->cursorItem = ITEM_NONE;

    BoxApp_GiveItemToSelectedMon(boxApp, item, boxAppMan);
}

void BoxApp_SwapMonAndCursorItems(BoxApplication *boxApp, BoxApplicationManager *boxAppMan)
{
    PCMonPreview *preview = &boxApp->pcMonPreview;
    u16 item = boxApp->cursorItem;
    boxApp->cursorItem = preview->heldItem;

    BoxApp_GiveItemToSelectedMon(boxApp, item, boxAppMan);
}

void BoxApp_SetDialSelected(BoxApplication *boxApp, enum DialID dialID)
{
    boxApp->dialHelper.selectedDial = dialID;
}

void BoxApp_SetDialOffset(BoxApplication *boxApp, u32 offset)
{
    boxApp->dialHelper.dialOffset = offset;
}

void BoxApp_SetMarkingsButtonsScrollOffset(BoxApplication *boxApp, u32 offset)
{
    boxApp->dialHelper.markingsButtonsScrollOffset = offset;
}

void BoxApp_SetDialScrollDelta(BoxApplication *boxApp, int amount)
{
    boxApp->dialHelper.scrollDelta = amount;
}

void BoxApp_SetMonSpriteTransparencyMask(BoxApplication *boxApp, u32 mask)
{
    if (mask == 0) {
        boxApp->boxSettings.monSpriteTransparencyMask = 0;
    } else {
        boxApp->boxSettings.monSpriteTransparencyMask ^= (1 << (mask - 1));
    }
}

void BoxApp_ToggleCursorFastMode(BoxApplication *boxApp)
{
    boxApp->boxSettings.isCursorFastMode ^= 1;
}

MessageLoader *BoxAppMan_GetBoxMessagesLoader(const BoxApplicationManager *boxAppMan)
{
    return boxAppMan->boxMessagesLoader;
}

const StringTemplate *BoxAppMan_GetMessageVariableBuffer(const BoxApplicationManager *boxAppMan)
{
    return boxAppMan->messageVariableBuffer;
}

int BoxAppMan_GetOptionsFrame(const BoxApplicationManager *boxAppMan)
{
    return Options_Frame(boxAppMan->options);
}

enum BoxMode BoxApp_GetBoxMode(const BoxApplication *boxApp)
{
    return boxApp->boxSettings.boxMode;
}

enum CursorLocation BoxApp_GetCursorLocation(const BoxApplication *boxApp)
{
    return boxApp->cursor.cursorLocation;
}

u32 BoxApp_GetCursorBoxCol(const BoxApplication *boxApp)
{
    return boxApp->cursor.boxCol;
}

u32 BoxApp_GetCursorBoxRow(const BoxApplication *boxApp)
{
    return boxApp->cursor.boxRow;
}

u32 BoxApp_GetCursorBoxPosition(const BoxApplication *boxApp)
{
    return boxApp->cursor.posInBox;
}

u32 BoxApp_GetCursorPartyPosition(const BoxApplication *boxApp)
{
    return boxApp->cursor.posInParty;
}

BOOL BoxApp_IsMonUnderCursor(const BoxApplication *boxApp)
{
    return boxApp->cursor.isMonUnderCursor;
}

u32 BoxApp_GetPreviewMonSource(const BoxApplication *boxApp)
{
    return boxApp->cursor.previewMonSource;
}

BOOL BoxApp_IsCursorMonFromParty(const BoxApplication *boxApp)
{
    if (boxApp->cursor.previewMonSource) { // this can never be 0, so this will effectively always be true
        return boxApp->selection.isCursorMonFromParty;
    }

    return FALSE;
}

BOOL BoxApp_IsMonAvailableToCursor(const BoxApplication *boxApp)
{
    const BoxCursor *cursor = &boxApp->cursor;

    if (cursor->previewMonSource == PREVIEW_MON_IN_CURSOR || cursor->previewMonSource == PREVIEW_MON_FROM_SELECTION) {
        return TRUE;
    }

    if (boxApp->cursor.isMonUnderCursor) {
        return TRUE;
    }

    return FALSE;
}

u32 BoxApp_GetCurrentBox(const BoxApplication *boxApp)
{
    return boxApp->customization.boxID;
}

const PCMonPreview *BoxApp_GetPCMonPreview(const BoxApplication *boxApp)
{
    return &boxApp->pcMonPreview;
}

u32 BoxApp_GetPreviewedMonHeldItem(const BoxApplication *boxApp)
{
    if (BoxApp_IsMonAvailableToCursor(boxApp)) {
        return boxApp->pcMonPreview.heldItem;
    }

    return ITEM_NONE;
}

const BoxCustomization *BoxApp_GetBoxCustomization(const BoxApplication *boxApp)
{
    return &boxApp->customization;
}

const PCBoxes *BoxApp_GetPCBoxes(const BoxApplication *boxApp)
{
    return boxApp->pcBoxes;
}

u32 BoxApp_GetBoxMessageID(const BoxApplication *boxApp)
{
    return boxApp->boxMessageID;
}

BoxPokemon *BoxApp_GetPreviewedBoxMon(const BoxApplication *boxApp)
{
    return boxApp->pcMonPreview.mon;
}

u32 BoxApp_GetPreviewedMonMarkings(const BoxApplication *boxApp)
{
    return boxApp->pcMonPreview.markings;
}

u32 BoxApp_GetBoxSelectionBoxID(const BoxApplication *boxApp)
{
    return boxApp->boxSelectionBoxID;
}

s32 BoxApp_GetDialScrollDelta(const BoxApplication *boxAppMan)
{
    return boxAppMan->dialHelper.scrollDelta;
}

u32 BoxApp_GetDialOffset(const BoxApplication *boxApp)
{
    return boxApp->dialHelper.dialOffset;
}

u32 BoxApp_GetMarkingsButtonsScrollOffset(const BoxApplication *boxApp)
{
    return boxApp->dialHelper.markingsButtonsScrollOffset;
}

u32 BoxApp_GetMonSpriteTransparencyMask(const BoxApplication *boxApp)
{
    if (BoxApp_GetBoxMode(boxApp) != PC_MODE_MOVE_ITEMS) {
        return boxApp->boxSettings.monSpriteTransparencyMask;
    } else {
        return 1;
    }
}

BOOL BoxApp_IsCursorFastMode(const BoxApplication *boxApp)
{
    return boxApp->boxSettings.isCursorFastMode;
}

void BoxApp_GetMultiSelectBoundingBox(const BoxApplication *boxApp, u32 *leftCol, u32 *rightCol, u32 *topRow, u32 *bottomRow)
{
    const BoxMonSelection *selection = &boxApp->selection;

    if (selection->selectionStartCol <= selection->selectionEndCol) {
        *leftCol = selection->selectionStartCol;
        *rightCol = selection->selectionEndCol;
    } else {
        *leftCol = selection->selectionEndCol;
        *rightCol = selection->selectionStartCol;
    }

    if (selection->selectionStartRow <= selection->selectionEndRow) {
        *topRow = selection->selectionStartRow;
        *bottomRow = selection->selectionEndRow;
    } else {
        *topRow = selection->selectionEndRow;
        *bottomRow = selection->selectionStartRow;
    }
}

BOOL BoxApp_IsMultiSelectSingleSelect(const BoxApplication *boxApp)
{
    const BoxMonSelection *selection = &boxApp->selection;

    if (selection->selectionStartCol == selection->selectionEndCol && selection->selectionStartRow == selection->selectionEndRow) {
        return TRUE;
    }

    return FALSE;
}

u32 BoxApp_GetMultiSelectTopLeftPos(const BoxApplication *boxApp)
{
    const BoxMonSelection *selection = &boxApp->selection;
    int col = boxApp->cursor.boxCol;
    int row = boxApp->cursor.boxRow;

    if (selection->selectionEndCol > selection->selectionStartCol) {
        col -= selection->selectionEndCol - selection->selectionStartCol;
    }

    if (selection->selectionEndRow > selection->selectionStartRow) {
        row -= selection->selectionEndRow - selection->selectionStartRow;
    }

    return row * MAX_PC_COLS + col;
}

u32 BoxApp_GetRelativeMonPosInMultiSelection(const BoxApplication *boxApp, u32 position)
{
    const BoxMonSelection *selection = &boxApp->selection;
    return selection->selectedMonsOrigBoxPos[position] - selection->origSelectionTopLeftPos;
}

u32 BoxApp_GetCursorItem(const BoxApplication *boxApp)
{
    return boxApp->cursorItem;
}

u32 BoxApp_GetCursorOrPreviewedItem(const BoxApplication *boxApp)
{
    u32 cursorItem = BoxApp_GetCursorItem(boxApp);

    if (cursorItem != ITEM_NONE) {
        return cursorItem;
    }

    return BoxApp_GetPreviewedMonHeldItem(boxApp);
}

u32 BoxApp_GetCompareMonSlot(const BoxApplication *boxApp)
{
    return boxApp->compareModeHelper.compareMonSlot;
}

u32 BoxApp_GetCompareMode(const BoxApplication *boxApp)
{
    return boxApp->compareModeHelper.compareMode;
}

const PCCompareMon *BoxApp_GetCompareMonFrom(const BoxApplication *boxApp, int compareMonSlot)
{
    return &boxApp->compareModeHelper.compareMons[compareMonSlot];
}

BOOL BoxApp_CompareSlotHasMon(const BoxApplication *boxApp, int compareMonSlot)
{
    return boxApp->compareModeHelper.compareSlotHasMon[compareMonSlot];
}

BOOL BoxApp_IsCompareButtonPressed(const BoxApplication *boxApp)
{
    return boxApp->compareModeHelper.isCompareButtonPressed;
}

BOOL BoxApp_IsPreviewedMonEgg(const BoxApplication *boxApp)
{
    return boxApp->pcMonPreview.isEgg;
}

u32 BoxApp_GetPreviewedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest)
{
    if (BoxApp_GetPreviewMonSource(boxApp) == PREVIEW_MON_UNDER_CURSOR) {
        if (BoxApp_GetCursorLocation(boxApp) == CURSOR_IN_BOX) {
            return BoxPokemon_GetValue(boxApp->pcMonPreview.mon, value, dest);
        }
    } else {
        BoxMonSelection *selection = &boxApp->selection;

        if (selection->isCursorMonFromParty == FALSE) {
            return BoxPokemon_GetValue(boxApp->pcMonPreview.mon, value, dest);
        }
    }

    return Pokemon_GetValue(boxApp->pcMonPreview.mon, value, dest);
}

u32 BoxApp_GetPreviewedOrSelectedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest)
{
    if (BoxApp_GetCursorLocation(boxApp) == CURSOR_IN_BOX) {
        return BoxPokemon_GetValue(boxApp->pcMonPreview.mon, value, dest);
    } else {
        return Pokemon_GetValue(boxApp->cursor.mon, value, dest);
    }
}

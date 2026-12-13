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

static void BoxAppMan_RegisterCursorLocationInputHandler(BoxApplicationManager *boxAppMan, CursorLocationInputHandler cursorLocationInputHandler);
void BoxAppMan_RegisterBoxApplicationAction(BoxApplicationManager *boxAppMan, BoxApplicationAction boxApplicationAction);
void BoxAppMan_ClearBoxApplicationAction(BoxApplicationManager *boxAppMan);
static CursorLocationInputHandler BoxAppMan_GetCursorLocationInputHandler(BoxApplicationManager *boxAppMan);
static void BoxAppMan_FlagRecordBoxUseInJournal(BoxApplicationManager *boxAppMan);
static void BoxAppMan_LogInAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_ReturnToBoxFadeAction(BoxApplicationManager *boxAppMan, u32 *state);
static inline BOOL BoxAppMan_TryHandleMainTouchScreenButton(BoxApplicationManager *boxAppMan);
static int BoxAppMan_CursorInBoxInputHandler(BoxApplicationManager *boxAppMan);
static BOOL BoxAppMan_IsPreviewedMonHoldingMailOrHasBallCapsule(BoxApplicationManager *boxAppMan, int *destMessageID);
static int BoxAppMan_CursorInPartyInputHandler(BoxApplicationManager *boxAppMan);
static int BoxAppMan_CursorOnHeaderInputHandler(BoxApplicationManager *boxAppMan);
static int BoxAppMan_CursorOnCloseInputHandler(BoxApplicationManager *boxAppMan);
static int BoxAppMan_CursorOnPartyButtonInputHandler(BoxApplicationManager *boxAppMan);
static void BoxAppMan_InitSummary(BoxApplicationManager *boxAppMan);
static int BoxAppMan_LogOffScreenFade(BoxApplicationManager *boxAppMan);
static void BoxAppMan_CloseBoxAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_ContinueBoxOperationsAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_MonCursorMenuAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_MonItemMenuAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_BoxHeaderMenuAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_BoxJumpAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_WallpaperMenu(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_MarkAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_MultiSelectAction(BoxApplicationManager *boxAppMan, u32 *state);
static BOOL BoxApp_IsBoxUnderSelectedMonsEmpty(const BoxApplication *boxApp);
static void BoxAppMan_PickUpMonAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_PlaceMonAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_ShiftMonAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_WithdrawMonAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_StoreMonAction(BoxApplicationManager *boxAppMan, u32 *state);
static BOOL BoxAppMan_OnLastAliveMon(BoxApplicationManager *boxAppMan);
static BOOL BoxAppMan_CheckReleaseMonValid(BoxApplicationManager *boxAppMan, int *destBoxMessageID);
static void BoxAppMan_ReleaseMonAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_CheckShouldMonReturn(BoxApplicationManager *boxAppMan);
static void CheckLastMonWithReleaseBlockingMove(SysTask *task, void *releaseMon);
static BOOL BoxPokemon_HasMove(BoxPokemon *boxMon, u16 move);
static void BoxAppMan_RenameBoxAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_OpenSummaryAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxApp_SetCursorPosToSummaryMonPos(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
static void BoxAppMan_GiveItemFromBagAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_MonItemHeldAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_PutAwayItemAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxAppMan_DisplayItemInfoAction(BoxApplicationManager *boxAppMan, u32 *state);
static void BoxSelectorPopup_Init(BoxApplicationManager *boxAppMan, u32 boxID, u32 boxMessageID);
static void BoxSelectorPopup_Reset(BoxApplicationManager *boxAppMan);
static BOOL BoxAppMan_TrySelectBoxFromPopup(BoxApplicationManager *boxAppMan);
static void BoxAppMan_ChangeToNewBoxAction(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_TouchScreenBoxJump(BoxApplicationManager *boxAppMan, u32 *state);
void BoxAppMan_MarkingsFilterAction(BoxApplicationManager *boxAppMan, u32 *state);
static BOOL BoxAppMan_TryPressMarkingsButton(BoxApplicationManager *boxAppMan);
static void BoxApp_BoxTouchScreenMarkingsButtonHandler(u32 buttonIndex, enum TouchScreenButtonState buttonTouchState, void *context);
static void BoxAppMan_Load(BoxApplicationManager *boxAppMan, PokemonStorageSession *pokemonStorageSession);
static void BoxAppMan_Free(BoxApplicationManager *boxAppMan);
static void BoxSettings_Init(BoxSettings *boxSettings, enum BoxMode boxMode);
static void BoxAppMan_InitCursor(BoxApplicationManager *boxAppMan);
static void BoxMonSelection_Init(BoxMonSelection *selection);
static void BoxMonSelection_Free(BoxMonSelection *selection);
static void PCBoxes_InitCustomization(PCBoxes *pcBoxes, BoxCustomization *customization);
static void Customization_Free(BoxCustomization *customization);
static void PCMonPreview_Init(PCMonPreview *preview);
static void PCMonPreview_Free(PCMonPreview *preview);
static void PCCompareHelper_Init(CompareModeHelper *compareHelper);
static void PCCompareHelper_Free(CompareModeHelper *compareHelper);
static void BoxDialHelper_Init(BoxDialHelper *dialHelper);
static void PCBoxes_LoadCustomization(const PCBoxes *pcBoxes, BoxCustomization *customization);
static void BoxApp_LoadWallpaper(BoxApplication *boxApp, PCBoxes *pcBoxes);
static BOOL BoxAppMan_TryMoveCursorFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan);
static BOOL BoxApp_TryMoveCursor(BoxApplication *boxApp, int colChange, int rowChange);
static enum CursorMovementState BoxAppMan_TryMoveSelectionFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan);
static enum CursorMovementState BoxApp_TryMoveSelection(BoxApplication *boxApp, int colChange, int rowChange);
static void BoxAppMan_MoveCursorToParty(BoxApplicationManager *boxAppMan);
static void BoxAppMan_ReturnCursorToBox(BoxApplicationManager *boxAppMan);
void BoxAppMan_TryPreviewCursorMon(BoxApplicationManager *boxAppMan);
BOOL BoxAppMan_TryPressTouchScreenButton(BoxApplicationManager *boxAppMan);
static void BoxAppMan_BoxTouchScreenButtonHandler(u32 buttonIndex, enum TouchScreenButtonState buttonTouchState, void *context);
static void BoxApp_SetBoxMessage(BoxApplication *boxApp, u32 boxMessageID);
static void BoxApp_SetCursorBoxLocation(BoxApplication *boxApp, u32 col, u32 row);
static void BoxAppMan_PickUpMon(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static void BoxAppMan_PickUpMultiSelectedMons(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static void BoxAppMan_ResetMultiSelectLocation(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static void BoxAppMan_SetMultiSelectionEndLocation(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static void BoxAppMan_PutDownCursorMon(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static void BoxAppMan_PutDownSelectedMons(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static void BoxAppMan_SwapMonInCursor(BoxApplicationManager *boxAppMan, BoxApplication *boxApp);
static BOOL BoxAppMan_TryStoreCursorMonInBox(BoxApplicationManager *boxAppMan, u32 boxID);
static BOOL BoxAppMan_TryStoreSelectedMonInBox(BoxApplicationManager *boxAppMan, u32 boxID);
static void BoxAppMan_RemoveCursorMon(BoxApplicationManager *boxAppMan);
static void BoxAppMan_RemoveMonUnderCursor(BoxApplicationManager *boxAppMan);
static void BoxApp_PreviewBoxMon(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);
static void BoxApp_LoadBoxMonIntoPreview(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);
static void BoxApp_LoadBoxMonIntoComparison(BoxApplication *boxApp, BoxPokemon *boxMon, BoxApplicationManager *boxAppMan);
static void BoxApp_ToggleCompareMonSlot(BoxApplication *boxApp);
static void BoxApp_NextCompareMode(BoxApplication *boxApp);
static void BoxApp_SetCompareButtonPressed(BoxApplication *boxApp, BOOL pressed);
static void BoxApp_SetPreviewedBoxMon(BoxApplication *boxApp, BoxPokemon *boxMon);
static void BoxApp_UpdatePreviewMonMarkings(BoxApplication *boxApp);
static void BoxApp_GiveItemToSelectedMon(BoxApplication *boxApp, u16 item, BoxApplicationManager *boxAppMan);
static void BoxApp_LoadRightBoxCustomization(BoxApplication *boxApp);
static void BoxApp_LoadLeftBoxCustomization(BoxApplication *boxApp);
void BoxApp_LoadCustomizationsFor(BoxApplication *boxApp, u32 boxID);
static void BoxApp_SetBoxSelectionBoxID(BoxApplication *boxApp, u32 boxID);
static void BoxApp_PickUpHeldItem(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
static void BoxApp_RemoveCursorItem(BoxApplication *boxApp);
static void BoxApp_GiveItemFromCursor(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
static void BoxApp_SwapMonAndCursorItems(BoxApplication *boxApp, BoxApplicationManager *boxAppMan);
void BoxApp_SetDialSelected(BoxApplication *boxApp, enum DialID dialID);
void BoxApp_SetDialOffset(BoxApplication *boxApp, u32 offset);
static void BoxApp_SetMarkingsButtonsScrollOffset(BoxApplication *boxApp, u32 offset);
void BoxApp_SetDialScrollDelta(BoxApplication *boxApp, int amount);
static void BoxApp_SetMonSpriteTransparencyMask(BoxApplication *boxApp, u32 mask);
static void BoxApp_ToggleCursorFastMode(BoxApplication *boxApp);
static u32 BoxApp_GetPreviewedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest);
static u32 BoxApp_GetPreviewedOrSelectedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest);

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

void BoxAppMan_TouchScreenBoxJump(BoxApplicationManager *boxAppMan, u32 *state)
{
    switch (*state) {
    case TOUCH_BOX_JUMP_START:
        Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
        BoxApp_SetDialSelected(&boxAppMan->boxApp, DIALS_BOX_JUMP);
        BoxApp_SetDialOffset(&boxAppMan->boxApp, BoxApp_GetCurrentBox(&boxAppMan->boxApp));
        BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_OpenOrCloseSelectedDial);
        BoxDial_Init(&boxAppMan->dial, MAIN_PC_LEFT_BUTTON_X, PC_DIAL_Y, PC_DIAL_INNER_RADIUS, PC_DIAL_OUTER_RADIUS);
        boxAppMan->dialBoxChanged = FALSE;
        boxAppMan->scrollEnded = TRUE;
        *state = TOUCH_BOX_JUMP_WAIT_FOR_INPUT_OR_JUMP;
        break;
    case TOUCH_BOX_JUMP_WAIT_FOR_INPUT_OR_JUMP:
        if (BoxGraphics_IsSysTaskDone(boxAppMan->boxGraphics, FUNC_BoxGraphics_OpenOrCloseSelectedDial) == FALSE) {
            break;
        }

        if (BoxAppMan_TryPressTouchScreenButton(boxAppMan)) {
            if (boxAppMan->touchScreenButtonPressed == MAIN_PC_RIGHT_BUTTON_ID) {
                if (BoxApp_GetBoxMode(&boxAppMan->boxApp) != PC_MODE_MOVE_ITEMS) {
                    BoxAppMan_RegisterBoxApplicationAction(boxAppMan, BoxAppMan_MarkingsFilterAction);
                } else {
                    Sound_PlayEffect(SEQ_SE_DP_BOX03_sseq);
                }
                break;
            }
        }

        if (JOY_NEW(PAD_PLUS_KEY_MASK | PAD_BUTTON_A | PAD_BUTTON_B)) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            BoxApp_SetDialSelected(&boxAppMan->boxApp, DIALS_NONE);
            BoxApp_SetDialOffset(&boxAppMan->boxApp, BoxApp_GetCurrentBox(&boxAppMan->boxApp));
            BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_OpenOrCloseSelectedDial);
            *state = TOUCH_BOX_JUMP_END;
            break;
        }

        if (boxAppMan->dialBoxChanged) {
            if (boxAppMan->scrollEnded) {
                if (++(boxAppMan->boxJumpDelayCounter) > BOX_JUMP_DELAY_FRAMES) {
                    u32 destinationBoxID = BoxApp_GetDialOffset(&boxAppMan->boxApp);

                    BoxApp_LoadCustomizationsFor(&boxAppMan->boxApp, destinationBoxID);
                    PCBoxes_SetCurrentBox(boxAppMan->pcBoxes, destinationBoxID);
                    BoxAppMan_TryPreviewCursorMon(boxAppMan);

                    if (BoxApp_GetPreviewMonSource(&boxAppMan->boxApp) == PREVIEW_MON_UNDER_CURSOR) {
                        BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_ClearMonPreview);
                    }

                    BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_ChangeToNewBox);
                    boxAppMan->dialBoxChanged = FALSE;
                    boxAppMan->boxJumpDelayCounter = 0;
                    *state = TOUCH_BOX_JUMP_WAIT_FOR_BOX_CHANGE;
                    break;
                }
            }
        }

        switch (BoxDial_HandleAction(&boxAppMan->dial)) {
        case BOX_DIAL_INITIAL_TOUCH:
            boxAppMan->unread_1FC = BoxApp_GetDialOffset(&boxAppMan->boxApp);
            boxAppMan->dialBoxChanged = FALSE;
            boxAppMan->dialScrollAmount = 0;
            boxAppMan->scrollEnded = FALSE;
            break;
        case BOX_DIAL_SCROLLING:
            int scrollAmount = BoxDial_CalcScrollAmount(&boxAppMan->dial);

            if (scrollAmount != boxAppMan->dialScrollAmount) {
                int scrollDelta = scrollAmount - boxAppMan->dialScrollAmount;
                int newOffset = BoxApp_GetDialOffset(&boxAppMan->boxApp) + scrollDelta;

                if (newOffset < 0) {
                    newOffset += MAX_PC_BOXES;
                } else if (newOffset >= MAX_PC_BOXES) {
                    newOffset -= MAX_PC_BOXES;
                }

                boxAppMan->dialScrollAmount = scrollAmount;
                BoxApp_SetDialOffset(&boxAppMan->boxApp, newOffset);
                BoxApp_SetDialScrollDelta(&boxAppMan->boxApp, scrollDelta);
                BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_UpdateSelectedDial);
                Sound_PlayEffect(SE_CONFIRM_sseq_3);
                *state = TOUCH_BOX_JUMP_END_SCROLL;
            }
            break;
        case BOX_DIAL_END_SCROLL:
            int currentBox = BoxApp_GetCurrentBox(&boxAppMan->boxApp);
            int selectedBox = BoxApp_GetDialOffset(&boxAppMan->boxApp);

            boxAppMan->dialBoxChanged = currentBox != selectedBox;
            boxAppMan->boxJumpDelayCounter = 0;
            boxAppMan->scrollEnded = TRUE;
            break;
        }
        break;
    case TOUCH_BOX_JUMP_END_SCROLL:
        if (boxAppMan->scrollEnded == FALSE) {
            if (BoxDial_HandleAction(&boxAppMan->dial) == BOX_DIAL_END_SCROLL) {
                int currentBox = BoxApp_GetCurrentBox(&boxAppMan->boxApp);
                int selectedBox = BoxApp_GetDialOffset(&boxAppMan->boxApp);

                boxAppMan->dialBoxChanged = currentBox != selectedBox;
                boxAppMan->boxJumpDelayCounter = 0;
                boxAppMan->scrollEnded = TRUE;
            }
        }

        if (BoxGraphics_IsSysTaskDone(boxAppMan->boxGraphics, FUNC_BoxGraphics_UpdateSelectedDial)) {
            *state = TOUCH_BOX_JUMP_WAIT_FOR_INPUT_OR_JUMP;
        }
        break;
    case TOUCH_BOX_JUMP_WAIT_FOR_BOX_CHANGE:
        if (BoxGraphics_IsSysTaskDone(boxAppMan->boxGraphics, FUNC_BoxGraphics_ChangeToNewBox)) {
            if (BoxApp_GetPreviewMonSource(&boxAppMan->boxApp) == PREVIEW_MON_UNDER_CURSOR && BoxApp_IsMonUnderCursor(&boxAppMan->boxApp)) {
                BoxGraphics_TaskHandler(boxAppMan->boxGraphics, FUNC_BoxGraphics_PreviewMon);
                *state = TOUCH_BOX_JUMP_WAIT_FOR_MON_PREVIEW;
            } else {
                *state = TOUCH_BOX_JUMP_WAIT_FOR_INPUT_OR_JUMP;
            }
        }
        break;
    case TOUCH_BOX_JUMP_WAIT_FOR_MON_PREVIEW:
        if (BoxGraphics_IsSysTaskDone(boxAppMan->boxGraphics, FUNC_BoxGraphics_PreviewMon)) {
            *state = TOUCH_BOX_JUMP_WAIT_FOR_INPUT_OR_JUMP;
        }
        break;
    case TOUCH_BOX_JUMP_END:
        if (BoxGraphics_CheckAllTasksDone(boxAppMan->boxGraphics)) {
            BoxAppMan_ClearBoxApplicationAction(boxAppMan);
        }
        break;
    }
}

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

MessageLoader *BoxAppMan_GetBoxMessagesLoader(const BoxApplicationManager *boxAppMan);

const StringTemplate *BoxAppMan_GetMessageVariableBuffer(const BoxApplicationManager *boxAppMan);

int BoxAppMan_GetOptionsFrame(const BoxApplicationManager *boxAppMan);

enum BoxMode BoxApp_GetBoxMode(const BoxApplication *boxApp);

enum CursorLocation BoxApp_GetCursorLocation(const BoxApplication *boxApp);

u32 BoxApp_GetCursorBoxCol(const BoxApplication *boxApp);

u32 BoxApp_GetCursorBoxRow(const BoxApplication *boxApp);

u32 BoxApp_GetCursorBoxPosition(const BoxApplication *boxApp);

u32 BoxApp_GetCursorPartyPosition(const BoxApplication *boxApp);

BOOL BoxApp_IsMonUnderCursor(const BoxApplication *boxApp);

u32 BoxApp_GetPreviewMonSource(const BoxApplication *boxApp);

BOOL BoxApp_IsCursorMonFromParty(const BoxApplication *boxApp);

BOOL BoxApp_IsMonAvailableToCursor(const BoxApplication *boxApp);

u32 BoxApp_GetCurrentBox(const BoxApplication *boxApp);

const PCMonPreview *BoxApp_GetPCMonPreview(const BoxApplication *boxApp);

u32 BoxApp_GetPreviewedMonHeldItem(const BoxApplication *boxApp);

const BoxCustomization *BoxApp_GetBoxCustomization(const BoxApplication *boxApp);

const PCBoxes *BoxApp_GetPCBoxes(const BoxApplication *boxApp);

u32 BoxApp_GetBoxMessageID(const BoxApplication *boxApp);

BoxPokemon *BoxApp_GetPreviewedBoxMon(const BoxApplication *boxApp);

u32 BoxApp_GetPreviewedMonMarkings(const BoxApplication *boxApp);

u32 BoxApp_GetBoxSelectionBoxID(const BoxApplication *boxApp);

s32 BoxApp_GetDialScrollDelta(const BoxApplication *boxAppMan);

u32 BoxApp_GetDialOffset(const BoxApplication *boxApp);

u32 BoxApp_GetMarkingsButtonsScrollOffset(const BoxApplication *boxApp);

u32 BoxApp_GetMonSpriteTransparencyMask(const BoxApplication *boxApp);

BOOL BoxApp_IsCursorFastMode(const BoxApplication *boxApp);

void BoxApp_GetMultiSelectBoundingBox(const BoxApplication *boxApp, u32 *leftCol, u32 *rightCol, u32 *topRow, u32 *bottomRow);

BOOL BoxApp_IsMultiSelectSingleSelect(const BoxApplication *boxApp);

u32 BoxApp_GetMultiSelectTopLeftPos(const BoxApplication *boxApp);

u32 BoxApp_GetRelativeMonPosInMultiSelection(const BoxApplication *boxApp, u32 position);

u32 BoxApp_GetCursorItem(const BoxApplication *boxApp);

u32 BoxApp_GetCursorOrPreviewedItem(const BoxApplication *boxApp);

u32 BoxApp_GetCompareMonSlot(const BoxApplication *boxApp);

u32 BoxApp_GetCompareMode(const BoxApplication *boxApp);

const PCCompareMon *BoxApp_GetCompareMonFrom(const BoxApplication *boxApp, int compareMonSlot);

BOOL BoxApp_CompareSlotHasMon(const BoxApplication *boxApp, int compareMonSlot);

BOOL BoxApp_IsCompareButtonPressed(const BoxApplication *boxApp);

BOOL BoxApp_IsPreviewedMonEgg(const BoxApplication *boxApp);

u32 BoxApp_GetPreviewedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest);

u32 BoxApp_GetPreviewedOrSelectedMonValue(BoxApplication *boxApp, enum PokemonDataParam value, void *dest);

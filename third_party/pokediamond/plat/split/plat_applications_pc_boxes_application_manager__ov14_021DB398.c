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

void BoxAppMan_Free(BoxApplicationManager *boxAppMan)
{
    TouchScreenActions_Free(boxAppMan->markingsButtonsAction);
    TouchScreenActions_Free(boxAppMan->mainBoxAndCompareButtonsAction);

    if (boxAppMan->mon) {
        Heap_Free(boxAppMan->mon);
    }

    StringTemplate_Free(boxAppMan->messageVariableBuffer);
    MessageLoader_Free(boxAppMan->boxMessagesLoader);
    MessageLoader_Free(boxAppMan->speciesNameLoader);
    MessageLoader_Free(boxAppMan->natureNameLoader);
    MessageLoader_Free(boxAppMan->abilityNameLoader);
    NamingScreenArgs_Free(boxAppMan->namingScreenArgs);

    PCMonPreview_Free(&boxAppMan->boxApp.pcMonPreview);
    BoxMonSelection_Free(&boxAppMan->boxApp.selection);
    Customization_Free(&boxAppMan->boxApp.customization);
    PCCompareHelper_Free(&boxAppMan->boxApp.compareModeHelper);

    Heap_Free(boxAppMan);
}

void BoxSettings_Init(BoxSettings *boxSettings, enum BoxMode boxMode)
{
    boxSettings->boxMode = boxMode;
    boxSettings->isCursorFastMode = FALSE;
    boxSettings->monSpriteTransparencyMask = 0;
}

void BoxAppMan_InitCursor(BoxApplicationManager *boxAppMan)
{
    BoxApplication *boxApp = &boxAppMan->boxApp;
    BoxCursor *cursor = &boxApp->cursor;

    BoxApp_SetCursorBoxLocation(boxApp, 0, 0);

    cursor->posInParty = 0;
    cursor->prevCursorLocation = CURSOR_IN_PARTY;

    switch (boxApp->boxSettings.boxMode) {
    case PC_MODE_DEPOSIT:
        cursor->cursorLocation = CURSOR_IN_PARTY;
        break;
    case PC_MODE_COMPARE:
        cursor->cursorLocation = CURSOR_ON_BOX_HEADER;
        break;
    default:
        cursor->cursorLocation = CURSOR_IN_BOX;
    }

    cursor->previewMonSource = PREVIEW_MON_UNDER_CURSOR;
    BoxAppMan_TryPreviewCursorMon(boxAppMan);
}

void BoxMonSelection_Init(BoxMonSelection *selection)
{
    selection->boxMon = Heap_Alloc(HEAP_ID_BOX_DATA, MAX_MONS_PER_BOX * BoxPokemon_GetStructSize());
    selection->selectedMonCount = 0;
    selection->isCursorMonFromParty = FALSE;
}

void BoxMonSelection_Free(BoxMonSelection *selection)
{
    Heap_Free(selection->boxMon);
}

void PCBoxes_InitCustomization(PCBoxes *pcBoxes, BoxCustomization *customization)
{
    customization->boxID = PCBoxes_GetCurrentBoxID(pcBoxes);
    customization->name = String_Init(PC_BOX_NAME_BUFFER_LEN, HEAP_ID_BOX_DATA);
    PCBoxes_LoadCustomization(pcBoxes, customization);
}

void Customization_Free(BoxCustomization *customization)
{
    String_Free(customization->name);
}

void PCMonPreview_Init(PCMonPreview *preview)
{
    preview->nickname = String_Init(MON_NAME_LEN + 2, HEAP_ID_BOX_DATA);
    preview->speciesName = String_Init(MON_NAME_LEN + 2, HEAP_ID_BOX_DATA);
    preview->heldItemName = String_Init(ITEM_NAME_LEN, HEAP_ID_BOX_DATA);
    preview->nature = String_Init(NATURE_NAME_LEN, HEAP_ID_BOX_DATA);
    preview->ability = String_Init(ABILITY_NAME_LEN, HEAP_ID_BOX_DATA);
}

void PCMonPreview_Free(PCMonPreview *preview)
{
    String_Free(preview->nickname);
    String_Free(preview->speciesName);
    String_Free(preview->heldItemName);
    String_Free(preview->nature);
    String_Free(preview->ability);
}

void PCCompareHelper_Init(CompareModeHelper *compareHelper)
{
    compareHelper->compareMonSlot = 0;
    compareHelper->compareMode = COMPARE_BATTLE_STATS;
    compareHelper->isCompareButtonPressed = FALSE;

    for (int i = 0; i < NUM_COMPARE_SLOTS; i++) {
        compareHelper->compareSlotHasMon[i] = FALSE;
        compareHelper->compareMons[i].monName = String_Init(MON_NAME_LEN + 2, HEAP_ID_BOX_DATA);
        compareHelper->compareMons[i].nature = String_Init(NATURE_NAME_LEN, HEAP_ID_BOX_DATA);
    }
}

void PCCompareHelper_Free(CompareModeHelper *compareHelper)
{
    for (int i = 0; i < NUM_COMPARE_SLOTS; i++) {
        String_Free(compareHelper->compareMons[i].monName);
        String_Free(compareHelper->compareMons[i].nature);
    }
}

void BoxDialHelper_Init(BoxDialHelper *dialHelper)
{
    dialHelper->selectedDial = DIALS_NONE;
    dialHelper->dialOffset = 0;
    dialHelper->markingsButtonsScrollOffset = 0;
    dialHelper->scrollDelta = 0;
}

void PCBoxes_LoadCustomization(const PCBoxes *pcBoxes, BoxCustomization *customization)
{
    customization->wallpaper = PCBoxes_GetWallpaper(pcBoxes, customization->boxID);
    PCBoxes_BufferBoxName(pcBoxes, customization->boxID, customization->name);
}

void BoxApp_LoadWallpaper(BoxApplication *boxApp, PCBoxes *pcBoxes)
{
    BoxCustomization *customization = &boxApp->customization;
    customization->wallpaper = PCBoxes_GetWallpaper(pcBoxes, customization->boxID);
}

BOOL BoxAppMan_TryMoveCursorFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan)
{
    BOOL cursorMoved = FALSE;

    do {
        if (heldKeys & PAD_KEY_LEFT) {
            cursorMoved = BoxApp_TryMoveCursor(&boxAppMan->boxApp, -1, 0);
            break;
        }

        if (heldKeys & PAD_KEY_RIGHT) {
            cursorMoved = BoxApp_TryMoveCursor(&boxAppMan->boxApp, 1, 0);
            break;
        }

        if (heldKeys & PAD_KEY_UP) {
            cursorMoved = BoxApp_TryMoveCursor(&boxAppMan->boxApp, 0, -1);
            break;
        }

        if (heldKeys & PAD_KEY_DOWN) {
            cursorMoved = BoxApp_TryMoveCursor(&boxAppMan->boxApp, 0, 1);
            break;
        }
    } while (FALSE);

    if (cursorMoved == TRUE) {
        BoxAppMan_TryPreviewCursorMon(boxAppMan);
    }

    return cursorMoved;
}

BOOL BoxApp_TryMoveCursor(BoxApplication *boxApp, int colChange, int rowChange)
{
    BoxCursor *cursor = &boxApp->cursor;

    switch (cursor->cursorLocation) {
    case CURSOR_IN_BOX:
        if (colChange != 0) {
            int newCol = cursor->boxCol += colChange;

            if (newCol < 0) {
                newCol = MAX_PC_COLS - 1;
            } else if (newCol >= MAX_PC_COLS) {
                newCol = 0;
            }

            BoxApp_SetCursorBoxLocation(boxApp, newCol, cursor->boxRow);

            return TRUE;
        } else if (rowChange != 0) {
            int newRow = cursor->boxRow + rowChange;

            if (newRow < 0) {
                newRow = 0;
                cursor->cursorLocation = CURSOR_ON_BOX_HEADER;
            } else if (newRow > MAX_PC_ROWS - 1) {
                newRow = MAX_PC_ROWS - 1;
                cursor->cursorLocation = cursor->boxCol == MAX_PC_COLS - 1 ? CURSOR_ON_CLOSE_BUTTON : CURSOR_ON_PARTY_BUTTON;
            }

            BoxApp_SetCursorBoxLocation(boxApp, cursor->boxCol, newRow);
            return TRUE;
        }
        break;

    case CURSOR_ON_BOX_HEADER:
        if (rowChange > 0) {
            cursor->cursorLocation = CURSOR_IN_BOX;
            BoxApp_SetCursorBoxLocation(boxApp, cursor->boxCol, 0);
            return TRUE;
        } else if (rowChange < 0) {
            cursor->cursorLocation = cursor->boxCol == MAX_PC_COLS - 1 ? CURSOR_ON_CLOSE_BUTTON : CURSOR_ON_PARTY_BUTTON;
            return TRUE;
        }
        break;
    case CURSOR_ON_CLOSE_BUTTON:
        if (rowChange < 0) {
            cursor->cursorLocation = CURSOR_IN_BOX;
            BoxApp_SetCursorBoxLocation(boxApp, cursor->boxCol, MAX_PC_ROWS - 1);
            return TRUE;
        } else if (rowChange > 0) {
            cursor->cursorLocation = CURSOR_ON_BOX_HEADER;
            return TRUE;
        } else if (colChange != 0) {
            cursor->cursorLocation = CURSOR_ON_PARTY_BUTTON;
            return TRUE;
        }
        break;
    case CURSOR_ON_PARTY_BUTTON:
        if (rowChange < 0) {
            cursor->cursorLocation = CURSOR_IN_BOX;
            BoxApp_SetCursorBoxLocation(boxApp, cursor->boxCol, MAX_PC_ROWS - 1);
            return TRUE;
        }

        if (rowChange > 0) {
            cursor->cursorLocation = CURSOR_ON_BOX_HEADER;
            return TRUE;
        }

        if (colChange != 0) {
            cursor->cursorLocation = CURSOR_ON_CLOSE_BUTTON;
            return TRUE;
        }
        break;
    case CURSOR_IN_PARTY:
        u32 initialPosition = cursor->posInParty;

        if (rowChange < 0) {
            if (initialPosition == MAX_PARTY_SIZE) {
                cursor->posInParty = MAX_PARTY_SIZE - 1;
            } else {
                cursor->posInParty -= PARTY_DISPLAY_COLS;

                if (cursor->posInParty < 0) {
                    cursor->posInParty = MAX_PARTY_SIZE;
                }
            }
        } else if (rowChange > 0) {
            if (initialPosition == MAX_PARTY_SIZE) {
                cursor->posInParty = 0;
            } else {
                cursor->posInParty += PARTY_DISPLAY_COLS;

                if (cursor->posInParty >= MAX_PARTY_SIZE) {
                    cursor->posInParty = MAX_PARTY_SIZE;
                }
            }
        } else if (colChange < 0) {
            if (initialPosition & 1) {
                cursor->posInParty -= 1;
            }
        } else if (colChange > 0) {
            if (initialPosition != MAX_PARTY_SIZE) {
                if ((initialPosition & 1) == 0) {
                    cursor->posInParty += 1;
                }
            }
        }

        if (initialPosition != cursor->posInParty) {
            return TRUE;
        }
        break;
        break;
    }

    return FALSE;
}

enum CursorMovementState BoxAppMan_TryMoveSelectionFromUserInput(u32 heldKeys, BoxApplicationManager *boxAppMan)
{
    enum CursorMovementState cursorMovement = CURSOR_NO_MOVEMENT;

    do {
        if (heldKeys & PAD_KEY_LEFT) {
            cursorMovement = BoxApp_TryMoveSelection(&boxAppMan->boxApp, -1, 0);
            break;
        }

        if (heldKeys & PAD_KEY_RIGHT) {
            cursorMovement = BoxApp_TryMoveSelection(&boxAppMan->boxApp, 1, 0);
            break;
        }

        if (heldKeys & PAD_KEY_UP) {
            cursorMovement = BoxApp_TryMoveSelection(&boxAppMan->boxApp, 0, -1);
            break;
        }

        if (heldKeys & PAD_KEY_DOWN) {
            cursorMovement = BoxApp_TryMoveSelection(&boxAppMan->boxApp, 0, 1);
            break;
        }

        if (heldKeys & PAD_BUTTON_L) {
            cursorMovement = CURSOR_MOVE_TO_LEFT_BOX;
            break;
        }

        if (heldKeys & PAD_BUTTON_R) {
            cursorMovement = CURSOR_MOVE_TO_RIGHT_BOX;
            break;
        }
    } while (FALSE);

    if (cursorMovement == CURSOR_MOVE) {
        BoxAppMan_TryPreviewCursorMon(boxAppMan);
    }

    return cursorMovement;
}

enum CursorMovementState BoxApp_TryMoveSelection(BoxApplication *boxApp, int colChange, int rowChange)
{
    BoxCursor *cursor = &boxApp->cursor;
    const BoxMonSelection *selection = &boxApp->selection;

    if (cursor->cursorLocation == CURSOR_IN_BOX) {
        if (colChange != 0) {
            int newCol = cursor->boxCol + colChange;

            if (BoxApp_GetPreviewMonSource(boxApp) & PREVIEW_MON_SELECTION) {
                int selectionLeftCol, selectionRightCol;

                selectionLeftCol = selectionRightCol = newCol;

                if (selection->selectionEndCol > selection->selectionStartCol) {
                    selectionLeftCol -= selection->selectionEndCol - selection->selectionStartCol;
                } else {
                    selectionRightCol += selection->selectionStartCol - selection->selectionEndCol;
                }

                if (selectionLeftCol < 0) {
                    return CURSOR_MOVE_TO_LEFT_BOX;
                }

                if (selectionRightCol >= MAX_PC_COLS) {
                    return CURSOR_MOVE_TO_RIGHT_BOX;
                }
            } else {
                if (newCol < 0 || newCol >= MAX_PC_COLS) {
                    return CURSOR_STOP;
                }
            }

            BoxApp_SetCursorBoxLocation(boxApp, newCol, cursor->boxRow);
            return CURSOR_MOVE;
        }

        if (rowChange != 0) {
            int newRow = cursor->boxRow + rowChange;

            if (BoxApp_GetPreviewMonSource(boxApp) & PREVIEW_MON_SELECTION) {
                int selectionTopRow, selectionBottomRow;

                selectionTopRow = selectionBottomRow = newRow;

                if (selection->selectionEndRow > selection->selectionStartRow) {
                    selectionTopRow -= selection->selectionEndRow - selection->selectionStartRow;
                } else {
                    selectionBottomRow += selection->selectionStartRow - selection->selectionEndRow;
                }

                if (selectionTopRow < 0 || selectionBottomRow >= MAX_PC_ROWS) {
                    return CURSOR_STOP;
                }
            } else {
                if (newRow < 0 || newRow >= MAX_PC_ROWS) {
                    return CURSOR_STOP;
                }
            }

            BoxApp_SetCursorBoxLocation(boxApp, cursor->boxCol, newRow);
            return CURSOR_MOVE;
        }
    }

    GF_ASSERT(FALSE);
    return CURSOR_NO_MOVEMENT;
}

void BoxAppMan_MoveCursorToParty(BoxApplicationManager *boxAppMan)
{
    BoxApplication *boxApp = &boxAppMan->boxApp;
    BoxCursor *cursor = &boxApp->cursor;

    if (BoxApp_GetPreviewMonSource(boxApp) == PREVIEW_MON_IN_CURSOR) {
        cursor->posInParty = Party_GetCurrentCount(boxAppMan->party);

        if (cursor->posInParty >= MAX_PARTY_SIZE) {
            cursor->posInParty = MAX_PARTY_SIZE - 1;
        }
    } else {
        cursor->posInParty = 0;
    }

    cursor->prevCursorLocation = cursor->cursorLocation;
    cursor->cursorLocation = CURSOR_IN_PARTY;

    BoxAppMan_TryPreviewCursorMon(boxAppMan);
}

void BoxAppMan_ReturnCursorToBox(BoxApplicationManager *boxAppMan)
{
    BoxCursor *cursor = &boxAppMan->boxApp.cursor;
    cursor->cursorLocation = CURSOR_IN_BOX;

    if (cursor->prevCursorLocation != CURSOR_IN_BOX) {
        BoxApp_SetCursorBoxLocation(&boxAppMan->boxApp, 0, 0);
    }

    BoxAppMan_TryPreviewCursorMon(boxAppMan);
}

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

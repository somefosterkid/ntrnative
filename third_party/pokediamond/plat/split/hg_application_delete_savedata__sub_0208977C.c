#include "application/delete_savedata.h"

#include "global.h"

#include "msgdata/msg/msg_0007.h"

#include "bg_window.h"
#include "font.h"
#include "list_menu_2d.h"
#include "main.h"
#include "msgdata.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_02004A44.h"
#include "system.h"
#include "text.h"
#include "unk_02005D10.h"

typedef enum DeleteSavedataApp_MainState {
    MAINSTATE_ASK_TO_DELETE,
    MAINSTATE_HANDLE_INPUT,
    MAINSTATE_ASK_TO_CONFIRM,
    MAINSTATE_HANDLE_CONFIRMATION,
    MAINSTATE_PRINT_DELETING_MESSAGE,
    MAINSTATE_DELETE_DATA,
    MAINSTATE_EXIT,
} DeleteSavedataApp_MainState;

typedef enum DeleteSavedataApp_PrintState {
    PRINTSTATE_PRINT_TEXT,
    PRINTSTATE_WAIT_FOR_PRINTER,
    PRINTSTATE_EXIT,
} DeleteSavedataApp_PrintState;

typedef struct DeleteSavedataApp_Data {
    enum HeapID heapID;
    DeleteSavedataApp_MainState mainState;
    DeleteSavedataApp_PrintState printState;
    u32 textPrinterId;
    String *textString;
    BgConfig *bgConfig;
    MsgData *msgData;
    Window window;
    struct ListMenu2D *yesNoMenu;
    SaveData *savedata;
    WaitingIcon *waitingIcon;
} DeleteSavedataApp_Data;

extern const WindowTemplate sDeleteSave_WindowTemplate2;

extern const WindowTemplate sDeleteSave_WindowTemplate1;

extern const GraphicsModes sDeleteSave_GraphicsModes;

extern const BgTemplate sDeleteSave_BgTemplate;

extern const GraphicsBanks sDeleteSave_GraphicsBanks;

extern const OverlayManagerTemplate gApplication_DeleteSave;

extern void sub_02005AF8(u32 a0);

void DeleteSavedataApp_OnVBlank(DeleteSavedataApp_Data *data);
void DeleteSavedataApp_SetupBgConfig(DeleteSavedataApp_Data *data);
void DeleteSavedataApp_FreeBgConfig(DeleteSavedataApp_Data *data);
void DeleteSavedataApp_SetupTextAndWindow(DeleteSavedataApp_Data *data);
void DeleteSavedataApp_FreeTextAndWindow(DeleteSavedataApp_Data *data);
BOOL DeleteSavedataApp_DoMainTask(DeleteSavedataApp_Data *data);
BOOL DeleteSavedataApp_PrintMessage(DeleteSavedataApp_Data *data, u32 msgNum, BOOL skipWaitingForAPress, u32 textSpeed);

BOOL DeleteSavedataApp_Init(OverlayManager *manager, int *state);

BOOL DeleteSavedataApp_Main(OverlayManager *manager, int *state);

BOOL DeleteSavedataApp_Exit(OverlayManager *manager, int *state);

void DeleteSavedataApp_OnVBlank(DeleteSavedataApp_Data *data);

void DeleteSavedataApp_SetupBgConfig(DeleteSavedataApp_Data *data);

void DeleteSavedataApp_FreeBgConfig(DeleteSavedataApp_Data *data);

void DeleteSavedataApp_SetupTextAndWindow(DeleteSavedataApp_Data *data);

void DeleteSavedataApp_FreeTextAndWindow(DeleteSavedataApp_Data *data) {
    RemoveWindow(&data->window);
    DestroyMsgData(data->msgData);
}

BOOL DeleteSavedataApp_DoMainTask(DeleteSavedataApp_Data *data) {
    BOOL ret = FALSE;

    switch (data->mainState) {
    case MAINSTATE_ASK_TO_DELETE:

        if (DeleteSavedataApp_PrintMessage(data, msg_0007_00000, TRUE, 4) == TRUE) {
            data->yesNoMenu = CreateYesNoMenu(data->bgConfig, &sDeleteSave_WindowTemplate2, 0x1D9, 3, 1, data->heapID);
            data->mainState = MAINSTATE_HANDLE_INPUT;
        }
        break;
    case MAINSTATE_HANDLE_INPUT: {
        u32 result = Handle2dMenuInput_DeleteOnFinish(data->yesNoMenu, data->heapID);
        switch (result) {
        case LIST_NO_MULTIPLE_SCROLL:
            data->mainState = MAINSTATE_ASK_TO_CONFIRM;
            break;
        case LIST_CANCEL:
            data->mainState = MAINSTATE_EXIT;
            break;
        }
        break;
    }
    case MAINSTATE_ASK_TO_CONFIRM:

        if (DeleteSavedataApp_PrintMessage(data, msg_0007_00001, TRUE, 4) == TRUE) {
            data->yesNoMenu = CreateYesNoMenu(data->bgConfig, &sDeleteSave_WindowTemplate2, 0x1D9, 3, 1, data->heapID);
            data->mainState = MAINSTATE_HANDLE_CONFIRMATION;
        }
        break;
    case MAINSTATE_HANDLE_CONFIRMATION: {
        u32 result = Handle2dMenuInput_DeleteOnFinish(data->yesNoMenu, data->heapID);
        switch (result) {
        case LIST_NO_MULTIPLE_SCROLL:
            data->mainState = MAINSTATE_PRINT_DELETING_MESSAGE;
            break;
        case LIST_CANCEL:
            data->mainState = MAINSTATE_EXIT;
            break;
        }
        break;
    }
    case MAINSTATE_PRINT_DELETING_MESSAGE:

        if (DeleteSavedataApp_PrintMessage(data, msg_0007_00002, TRUE, TEXT_SPEED_INSTANT) == TRUE) {
            data->waitingIcon = WaitingIcon_New(&data->window, 0x1E2);
            data->mainState = MAINSTATE_DELETE_DATA;
        }
        break;
    case MAINSTATE_DELETE_DATA:
        Save_DeleteAllData(data->savedata);
        sub_0200F450(data->waitingIcon);
        data->mainState = MAINSTATE_EXIT;
        break;
    case MAINSTATE_EXIT:
        BgClearTilemapBufferAndCommit(data->bgConfig, GF_BG_LYR_MAIN_0);
        ret = TRUE;
        break;
    }

    return ret;
}

BOOL DeleteSavedataApp_PrintMessage(DeleteSavedataApp_Data *data, u32 msgNum, BOOL skipWaitingForAPress, u32 textSpeed) {
    BOOL ret = FALSE;

    switch (data->printState) {
    case PRINTSTATE_PRINT_TEXT:
        FillWindowPixelRect(&data->window, 0xF, 0, 0, 216, 32);
        DrawFrameAndWindow2(&data->window, FALSE, 0x1E2, 2);

        data->textString = String_New(1024, data->heapID);
        ReadMsgDataIntoString(data->msgData, msgNum, data->textString);
        data->textPrinterId = AddTextPrinterParameterized(&data->window, FONT_MESSAGE, data->textString, 0, 0, textSpeed, NULL);

        if (textSpeed == TEXT_SPEED_INSTANT) {
            String_Delete(data->textString);

            // Skip waiting for the text printer to finish since the speed here was instant
            data->printState++;
        }

        data->printState++;
        break;
    case PRINTSTATE_WAIT_FOR_PRINTER:
        if (TextPrinterCheckActive(data->textPrinterId)) {
            break;
        }

        String_Delete(data->textString);
        data->printState++;
        break;
    case PRINTSTATE_EXIT:
        if (skipWaitingForAPress || (gSystem.newKeys & PAD_BUTTON_A)) {
            data->printState = PRINTSTATE_PRINT_TEXT;
            ret = TRUE;
        }
        break;
    }

    return ret;
}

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

BOOL DeleteSavedataApp_Exit(OverlayManager *manager, int *state) {
    DeleteSavedataApp_Data *data = OverlayManager_GetData(manager);
    enum HeapID heapID = data->heapID;

    OverlayManager_FreeData(manager);

    Heap_Destroy(heapID);

    OS_ResetSystem(0);

    return TRUE;
}

void DeleteSavedataApp_OnVBlank(DeleteSavedataApp_Data *data) {
    DoScheduledBgGpuUpdates(data->bgConfig);
}

void DeleteSavedataApp_SetupBgConfig(DeleteSavedataApp_Data *data) {
    GraphicsBanks banks = sDeleteSave_GraphicsBanks;
    GfGfx_SetBanks(&banks);

    data->bgConfig = BgConfig_Alloc(data->heapID);

    GraphicsModes modes = sDeleteSave_GraphicsModes;
    SetBothScreensModesAndDisable(&modes);

    BgTemplate template = sDeleteSave_BgTemplate;
    InitBgFromTemplate(data->bgConfig, GF_BG_LYR_MAIN_0, &template, GX_BGMODE_0);
    BgClearTilemapBufferAndCommit(data->bgConfig, GF_BG_LYR_MAIN_0);
    LoadUserFrameGfx2(data->bgConfig, GF_BG_LYR_MAIN_0, 0x1E2, 2, 0, data->heapID);
    LoadUserFrameGfx1(data->bgConfig, GF_BG_LYR_MAIN_0, 0x1D9, 3, 0, data->heapID);
    LoadFontPal0(GF_PAL_LOCATION_MAIN_BG, GF_PAL_SLOT_1_OFFSET, data->heapID);
    BG_ClearCharDataRange(GF_BG_LYR_MAIN_0, 32, 0, data->heapID);
    BG_SetMaskColor(GF_BG_LYR_MAIN_0, RGB(1, 1, 27));
    BG_SetMaskColor(GF_BG_LYR_SUB_0, RGB(1, 1, 27));
}

void DeleteSavedataApp_FreeBgConfig(DeleteSavedataApp_Data *data) {
    ToggleBgLayer(GF_BG_LYR_MAIN_0, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_MAIN_1, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_MAIN_2, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_MAIN_3, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_SUB_0, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_SUB_3, GF_PLANE_TOGGLE_OFF);

    FreeBgTilemapBuffer(data->bgConfig, GF_BG_LYR_MAIN_0);
    Heap_Free(data->bgConfig);
}

void DeleteSavedataApp_SetupTextAndWindow(DeleteSavedataApp_Data *data);

void DeleteSavedataApp_FreeTextAndWindow(DeleteSavedataApp_Data *data);

BOOL DeleteSavedataApp_DoMainTask(DeleteSavedataApp_Data *data);

BOOL DeleteSavedataApp_PrintMessage(DeleteSavedataApp_Data *data, u32 msgNum, BOOL skipWaitingForAPress, u32 textSpeed);

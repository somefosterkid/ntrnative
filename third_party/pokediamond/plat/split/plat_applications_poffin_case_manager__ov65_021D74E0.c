#include "applications/poffin_case/manager.h"

#include <nitro.h>

#include "applications/poffin_case/main.h"
#include "applications/poffin_case/menus.h"
#include "applications/poffin_case/sprites.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "poffin_sprite.h"
#include "poffin_types.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/graphics/poffin_case/poru_gra.naix"
#include "res/graphics/sprite_templates/poffin_case.h"
#include "res/text/bank/poffin_case.h"

typedef enum PoffinManagerState {
    STATE_SELECT_POFFIN = 0,
    STATE_INIT_ACTION_MENU,
    STATE_SELECT_ACTION,
    STATE_INIT_DELETE_POFFIN_CONFIRM,
    STATE_CONFIRM_DELETE_POFFIN,
    STATE_DELETE_POFFIN,
} PoffinManagerState;

typedef BOOL (*PoffinManagerStateFunc)(PoffinManager *);

int UpdateApp(PoffinManager *app);
int LoadApp(PoffinManager *app);
int UnloadApp(PoffinManager *app);
void SetGXBanks(void);
void InitBackgrounds(PoffinManager *app);
void FreeBackgrounds(PoffinManager *app);
void LoadGraphics(PoffinManager *app);
void Dummy(PoffinManager *app);
void InitWindows(PoffinManager *app);
void FreeWindows(PoffinManager *app);
void InitMessages(PoffinManager *app);
void FreeMessages(PoffinManager *app);
void InitSprites(PoffinManager *app);
void FreeSprites(PoffinManager *app);
int State_SelectPoffin(PoffinManager *app);
int State_InitActionMenu(PoffinManager *app);
int State_SelectAction(PoffinManager *app);
int State_InitDeletePoffinConfirm(PoffinManager *app);
int State_ConfirmDeletePoffin(PoffinManager *app);
int State_DeletePoffin(PoffinManager *app);

extern const PoffinManagerStateFunc sStateFuncs[];

BOOL PoffinManager_Init(ApplicationManager *appMan, int *unused)
{
    PoffinCaseAppData *caseData = ApplicationManager_Args(appMan);

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_POFFIN_MANAGER, 0x20000);

    PoffinManager *app = ApplicationManager_NewData(appMan, sizeof(PoffinManager), HEAP_ID_POFFIN_MANAGER);
    MI_CpuClear8(app, sizeof(PoffinManager));

    app->heapID = HEAP_ID_POFFIN_MANAGER;
    app->data = caseData;
    app->flavorFilter = caseData->flavorFilter;
    app->buttonHeld = 0xffff;

    return TRUE;
}

BOOL PoffinManager_Main(ApplicationManager *appMan, int *unused)
{
    PoffinManager *app = ApplicationManager_Data(appMan);

    if (UpdateApp(app)) {
        return TRUE;
    }

    return FALSE;
}

BOOL PoffinManager_Exit(ApplicationManager *appMan, int *unused)
{
    PoffinManager *app = ApplicationManager_Data(appMan);

    app->data->selectedPoffin = app->selectedPoffin;
    app->data->poffinRemoved = app->givePoffin;
    app->data->flavorFilter = app->flavorFilter;
    app->data->listPos = app->listPos;
    app->data->cursorPos = app->cursorPos;

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(app->heapID);

    return TRUE;
}

int UpdateApp(PoffinManager *app)
{
    switch (app->lifecycle) {
    case 0:
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();
        GXLayers_DisableEngineALayers();
        GXLayers_DisableEngineBLayers();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
        ResetVisibleHardwareWindows(DS_SCREEN_SUB);
        EnableTouchPad();
        InitializeTouchPad(4);
        break;
    case 1:
        if (!LoadApp(app)) {
            return FALSE;
        }

        app->dummy = 0;
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, app->heapID);
        break;
    case 2:
        PoffinManager_UpdateSprites(app);

        if (!IsScreenFadeDone()) {
            return FALSE;
        }
        break;
    case 3:
        PoffinManager_UpdateSprites(app);

        if (!sStateFuncs[app->state](app)) {
            return FALSE;
        }

        app->dummy = 0;
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, app->heapID);
        break;
    case 4:
        PoffinManager_UpdateSprites(app);

        if (!IsScreenFadeDone()) {
            return FALSE;
        }
        break;
    case 5:
        if (!UnloadApp(app)) {
            return FALSE;
        }
        break;
    case 6:
        DisableTouchPad();
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        SetVBlankCallback(NULL, NULL);
        GXLayers_DisableEngineALayers();
        GXLayers_DisableEngineBLayers();
        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);
        break;
    default:
        return TRUE;
    }

    app->lifecycle++;
    return FALSE;
}

void VBlankCallback(void *ptr);

int ProcessTouchScreenAction(PoffinManager *app);

BOOL State_SelectPoffin(PoffinManager *app);

BOOL State_InitActionMenu(PoffinManager *app);

BOOL State_SelectAction(PoffinManager *app);

BOOL State_InitDeletePoffinConfirm(PoffinManager *app);

BOOL State_ConfirmDeletePoffin(PoffinManager *app);

BOOL State_DeletePoffin(PoffinManager *app);

BOOL LoadApp(PoffinManager *app);

int UnloadApp(PoffinManager *app);

void SetGXBanks(void);

void InitBackgrounds(PoffinManager *app);

void FreeBackgrounds(PoffinManager *app);

void LoadGraphics(PoffinManager *poffinCase);

void Dummy(PoffinManager *app);

void InitWindows(PoffinManager *app);

void FreeWindows(PoffinManager *app);

void InitMessages(PoffinManager *app);

void FreeMessages(PoffinManager *app);

enum {
    SPRITE_TEMPLATE_LIST_0,
    SPRITE_TEMPLATE_LIST_1,
    SPRITE_TEMPLATE_LIST_2,
    SPRITE_TEMPLATE_FLAVOR_ICON,
    SPRITE_TEMPLATE_FLAVOR_BUTTON,
};

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void InitSprites(PoffinManager *app);

void FreeSprites(PoffinManager *app);

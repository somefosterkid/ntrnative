#include "applications/mail_viewer.h"

#include <nitro.h>

#include "constants/narc.h"

#include "applications/mail.h"

#include "bg_window.h"
#include "easy_chat_sentence.h"
#include "enums.h"
#include "font.h"
#include "game_options.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "vram_transfer.h"

#include "res/fonts/pl_font.naix"
#include "res/graphics/mail/mail.naix"
#include "res/graphics/windows/pl_winframe.naix"
#include "res/pokemon/pl_poke_icon.naix"
#include "res/text/bank/mail.h"

#define MAIL_SENTENCE_WINDOW_WIDTH  26
#define MAIL_SENTENCE_WINDOW_HEIGHT 4

#define MAIL_CONFIRM_CANCEL_WINDOW_WIDTH  8
#define MAIL_CONFIRM_CANCEL_WINDOW_HEIGHT 2

#define MAIL_OPTION_PALETTE_SLOT_START 34

#define BASE_TILE_MAIL_SENTENCE_WINDOW_1 (1023 - MAIL_SENTENCE_WINDOW_WIDTH * MAIL_SENTENCE_WINDOW_HEIGHT)
#define BASE_TILE_MAIL_SENTENCE_WINDOW_2 (BASE_TILE_MAIL_SENTENCE_WINDOW_1 - MAIL_SENTENCE_WINDOW_WIDTH * MAIL_SENTENCE_WINDOW_HEIGHT)
#define BASE_TILE_MAIL_SENTENCE_WINDOW_3 (BASE_TILE_MAIL_SENTENCE_WINDOW_2 - MAIL_SENTENCE_WINDOW_WIDTH * MAIL_SENTENCE_WINDOW_HEIGHT)
#define BASE_TILE_MAIL_CONFIRM_WINDOW    (BASE_TILE_MAIL_SENTENCE_WINDOW_3 - MAIL_CONFIRM_CANCEL_WINDOW_WIDTH * MAIL_CONFIRM_CANCEL_WINDOW_HEIGHT)
#define BASE_TILE_MAIL_CANCEL_WINDOW     (BASE_TILE_MAIL_CONFIRM_WINDOW - MAIL_CONFIRM_CANCEL_WINDOW_WIDTH * MAIL_CONFIRM_CANCEL_WINDOW_HEIGHT)
#define BASE_TILE_MAIL_MESSAGE_WINDOW    (BASE_TILE_MAIL_CANCEL_WINDOW - MAIL_CONFIRM_CANCEL_WINDOW_WIDTH * MAIL_CONFIRM_CANCEL_WINDOW_HEIGHT)
#define BASE_TILE_MAIL_YES_NO_MENU       (BASE_TILE_MAIL_MESSAGE_WINDOW - MESSAGE_WINDOW_TILE_COUNT)

enum MailViewerMode {
    MAIL_VIEWER_MODE_READ = 0,
    MAIL_VIEWER_MODE_WRITE,
    MAIL_VIEWER_MODE_CONFIRM_EMPTY,
    MAIL_VIEWER_MODE_CANCEL,
};

enum MailViewerState {
    MAIL_VIEWER_STATE_INIT = 0,
    MAIL_VIEWER_STATE_INIT_GRAPHICS,
    MAIL_VIEWER_STATE_FADE_IN,
    MAIL_VIEWER_STATE_MAIN,
    MAIL_VIEWER_STATE_FADE_OUT,
    MAIL_VIEWER_STATE_EXIT,
};

enum MailViewerWindow {
    MAIL_VIEWER_WINDOW_SENTENCE_1 = 0,
    MAIL_VIEWER_WINDOW_SENTENCE_2,
    MAIL_VIEWER_WINDOW_SENTENCE_3,
    MAIL_VIEWER_WINDOW_CONFIRM,
    MAIL_VIEWER_WINDOW_CANCEL,
    MAIL_VIEWER_WINDOW_MESSAGE,
    MAIL_VIEWER_WINDOW_COUNT,
};

enum VerticalSelectionIndex {
    SELECTION_INDEX_SENTENCE_1 = 0,
    SELECTION_INDEX_SENTENCE_2,
    SELECTION_INDEX_SENTENCE_3,
    SELECTION_INDEX_CONFIRM_CANCEL,
    VERTICAL_SELECTION_INDEX_COUNT,
};

typedef struct MailViewerApp {
    enum HeapID heapID;
    int state;
    u16 subState;
    u16 frame;
    u8 mode;
    u8 initialMode;
    u8 padding;
    u8 printerID;
    u8 textFrameDelay;
    u8 verticalSelectionIndex;
    u8 horizontalSelectionIndex;
    u8 pauseGlowEffect;
    u8 blendFraction;
    u8 blendDirection;
    u8 blendIndex;
    u8 prevBlendIndex;
    BgConfig *bgConfig;
    MailViewerAppArgs *args;
    MessageLoader *loader;
    void *dummy[1];
    u8 padding2[8];
    PaletteData *paletteData;
    void *backgroundNSCRBuffer;
    void *interfaceNSCRBuffer;
    NNSG2dScreenData *backgroundScreenData;
    NNSG2dScreenData *interfaceScreenData;
    Window windows[MAIL_VIEWER_WINDOW_COUNT];
    Menu *yesNoMenu;
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    ManagedSprite *managedSprites[MAIL_MAX_ICONS];
} MailViewerApp;

typedef BOOL (*MailViewerModeFunc)(MailViewerApp *mailViewerApp);

BOOL Main(MailViewerApp *mailViewerApp);
BOOL MailViewer_InitGraphics(MailViewerApp *mailViewerApp);
BOOL MailViewer_FreeResources(MailViewerApp *mailViewerApp);
void MailViewer_VBlankCallback(void *data);
static void MailViewer_InitBackgrounds(MailViewerApp *mailViewerApp);
static void MailViewer_TeardownBgs(MailViewerApp *mailViewerApp);
static void MailViewer_DrawMail(MailViewerApp *mailViewerApp);
static void MailViewer_FreeAssets(MailViewerApp *mailViewerApp);
static void MailViewer_AddWindows(MailViewerApp *mailViewerApp);
static void MailViewer_RemoveWindows(MailViewerApp *mailViewerApp);
static void MailViewer_PrintText(MailViewerApp *mailViewerApp);
static void MailViewer_InitSprites(MailViewerApp *mailViewerApp);
static void MailViewer_FreeSprites(MailViewerApp *mailViewerApp);

extern int gDummy; // necessary for matching

BOOL MailViewer_Init(ApplicationManager *appMan, int *state);

BOOL MailViewer_Main(ApplicationManager *appMan, int *state);

BOOL MailViewer_Exit(ApplicationManager *appMan, int *state);

BOOL MailViewer_AreSentencesEmpty(MailViewerApp *mailViewerApp);

BOOL MailViewer_HandleInput_Read(MailViewerApp *unused);

BOOL MailViewer_HandleInput_Write(MailViewerApp *mailViewerApp);

BOOL MailViewer_HandleConfirmEmpty(MailViewerApp *mailViewerApp);

void MailViewer_OpenYesNoMenu(MailViewerApp *mailViewerApp);

int MailViewer_CheckYesNoMenuInput(MailViewerApp *mailViewerApp);

BOOL MailViewer_HandleCancel(MailViewerApp *mailViewerApp);

BOOL Main(MailViewerApp *mailViewerApp)
{
    switch (mailViewerApp->state) {
    case MAIL_VIEWER_STATE_INIT:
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
        break;
    case MAIL_VIEWER_STATE_INIT_GRAPHICS:
        if (!MailViewer_InitGraphics(mailViewerApp)) {
            return FALSE;
        }

        SetVBlankCallback(MailViewer_VBlankCallback, mailViewerApp);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
        ResetScreenMasterBrightness(DS_SCREEN_MAIN);

        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 28, 4);

        PaletteData_StartFade(mailViewerApp->paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, -1, 16, 0, 0x0);
        break;
    case MAIL_VIEWER_STATE_FADE_IN:
        if (mailViewerApp->spriteMan != NULL) {
            SpriteSystem_DrawSprites(mailViewerApp->spriteMan);
        }

        if (PaletteData_GetSelectedBuffersMask(mailViewerApp->paletteData)) {
            return FALSE;
        }
        break;
    case MAIL_VIEWER_STATE_MAIN:
        static const MailViewerModeFunc funcs[] = {
            [MAIL_VIEWER_MODE_READ] = MailViewer_HandleInput_Read,
            [MAIL_VIEWER_MODE_WRITE] = MailViewer_HandleInput_Write,
            [MAIL_VIEWER_MODE_CONFIRM_EMPTY] = MailViewer_HandleConfirmEmpty,
            [MAIL_VIEWER_MODE_CANCEL] = MailViewer_HandleCancel,
        };

        if (mailViewerApp->spriteMan != NULL) {
            SpriteSystem_DrawSprites(mailViewerApp->spriteMan);
        }

        if (!funcs[mailViewerApp->mode](mailViewerApp)) {
            return FALSE;
        }

        PaletteData_StartFade(mailViewerApp->paletteData, PLTTBUF_MAIN_BG_F | PLTTBUF_MAIN_OBJ_F, 0xFFFF, -1, 0, 16, 0x0);
        break;
    case MAIL_VIEWER_STATE_FADE_OUT:
        if (PaletteData_GetSelectedBuffersMask(mailViewerApp->paletteData)) {
            if (mailViewerApp->spriteMan != NULL) {
                SpriteSystem_DrawSprites(mailViewerApp->spriteMan);
            }

            return FALSE;
        }

        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        SetVBlankCallback(NULL, NULL);
        GXLayers_DisableEngineALayers();
        GXLayers_DisableEngineBLayers();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);
        break;
    case MAIL_VIEWER_STATE_EXIT:
        if (MailViewer_FreeResources(mailViewerApp)) {
            return TRUE;
        }

        return FALSE;
    }

    mailViewerApp->state++;
    return FALSE;
}

void MailViewer_VBlankCallback(void *data);

void MailViewer_SelectedGlowEffectTask(SysTask *sysTask, void *data);

BOOL MailViewer_InitGraphics(MailViewerApp *mailViewerApp);

BOOL MailViewer_FreeResources(MailViewerApp *mailViewerApp);

void MailViewer_SetVRAMBanks(void);

void MailViewer_InitBackgrounds(MailViewerApp *mailViewerApp);

void MailViewer_TeardownBgs(MailViewerApp *mailViewerApp);

void MailViewer_DrawMail(MailViewerApp *mailViewerApp);

void MailViewer_FreeAssets(MailViewerApp *mailViewerApp);

void MailViewer_AddWindows(MailViewerApp *mailViewerApp);

void MailViewer_RemoveWindows(MailViewerApp *mailViewerApp);

void MailViewer_PrintText(MailViewerApp *mailViewerApp);

void MailViewer_InitSprites(MailViewerApp *mailViewerApp);

void MailViewer_FreeSprites(MailViewerApp *mailViewerApp);

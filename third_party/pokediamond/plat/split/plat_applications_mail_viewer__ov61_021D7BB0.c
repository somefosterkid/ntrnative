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

static BOOL Main(MailViewerApp *mailViewerApp);
static BOOL MailViewer_InitGraphics(MailViewerApp *mailViewerApp);
static BOOL MailViewer_FreeResources(MailViewerApp *mailViewerApp);
static void MailViewer_VBlankCallback(void *data);
void MailViewer_InitBackgrounds(MailViewerApp *mailViewerApp);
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

BOOL Main(MailViewerApp *mailViewerApp);

void MailViewer_VBlankCallback(void *data);

void MailViewer_SelectedGlowEffectTask(SysTask *sysTask, void *data);

BOOL MailViewer_InitGraphics(MailViewerApp *mailViewerApp);

BOOL MailViewer_FreeResources(MailViewerApp *mailViewerApp);

void MailViewer_SetVRAMBanks(void)
{
    GXBanks banks = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_64_E,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&banks);
}

void MailViewer_InitBackgrounds(MailViewerApp *mailViewerApp)
{
    MailViewer_SetVRAMBanks();

    mailViewerApp->bgConfig = BgConfig_New(mailViewerApp->heapID);

    GraphicsModes graphicsModes = {
        .displayMode = GX_DISPMODE_GRAPHICS,
        .mainBgMode = GX_BGMODE_0,
        .subBgMode = GX_BGMODE_0,
        .bg0As2DOr3D = GX_BG0_AS_2D
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplates[] = {
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xe800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xe000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    Bg_InitFromTemplate(mailViewerApp->bgConfig, BG_LAYER_MAIN_0, &bgTemplates[0], BG_TYPE_STATIC);
    Bg_InitFromTemplate(mailViewerApp->bgConfig, BG_LAYER_MAIN_1, &bgTemplates[1], BG_TYPE_STATIC);
    Bg_InitFromTemplate(mailViewerApp->bgConfig, BG_LAYER_MAIN_2, &bgTemplates[2], BG_TYPE_STATIC);
    Bg_InitFromTemplate(mailViewerApp->bgConfig, BG_LAYER_MAIN_3, &bgTemplates[3], BG_TYPE_STATIC);
    Bg_InitFromTemplate(mailViewerApp->bgConfig, BG_LAYER_SUB_0, &bgTemplates[4], BG_TYPE_STATIC);

    Bg_ClearTilemap(mailViewerApp->bgConfig, BG_LAYER_MAIN_0);
    Bg_ClearTilemap(mailViewerApp->bgConfig, BG_LAYER_MAIN_1);
    Bg_ClearTilemap(mailViewerApp->bgConfig, BG_LAYER_MAIN_2);
    Bg_ClearTilemap(mailViewerApp->bgConfig, BG_LAYER_MAIN_3);
    Bg_ClearTilemap(mailViewerApp->bgConfig, BG_LAYER_SUB_0);
    Bg_ClearTilesRange(BG_LAYER_MAIN_0, TILE_SIZE_4BPP, 0, mailViewerApp->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_1, TILE_SIZE_4BPP, 0, mailViewerApp->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_2, TILE_SIZE_4BPP, 0, mailViewerApp->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_3, TILE_SIZE_4BPP, 0, mailViewerApp->heapID);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, TILE_SIZE_4BPP, 0, mailViewerApp->heapID);
}

void MailViewer_TeardownBgs(MailViewerApp *mailViewerApp);

void MailViewer_DrawMail(MailViewerApp *mailViewerApp);

void MailViewer_FreeAssets(MailViewerApp *mailViewerApp);

void MailViewer_AddWindows(MailViewerApp *mailViewerApp);

void MailViewer_RemoveWindows(MailViewerApp *mailViewerApp);

void MailViewer_PrintText(MailViewerApp *mailViewerApp);

void MailViewer_InitSprites(MailViewerApp *mailViewerApp);

void MailViewer_FreeSprites(MailViewerApp *mailViewerApp);

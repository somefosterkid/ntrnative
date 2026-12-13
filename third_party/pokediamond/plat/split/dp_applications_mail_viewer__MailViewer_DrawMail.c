#include "pch/global_pch.h"
#define Bg_CopyToTilemapRect CopyToBgTilemapRect
#define Bg_FillTilemapRect FillBgTilemapRect
#define Bg_LoadPalette BG_LoadPlttData
#define Bg_LoadTiles BG_LoadCharTilesData
#define Bg_ScheduleTilemapTransfer ScheduleBgTilemapBufferTransfer
#define LoadMessageBoxGraphics sub_0200CD68
#define LoadStandardWindowGraphics LoadUserFrameGfx1
#define NARC_GetMemberSizeByIndexPair GetNarcMemberSizeByIdPair
#define NARC_ctor NARC_New
#define NARC_dtor NARC_Delete
#define PaletteData_AllocBuffer PaletteData_AllocBuffers
#define PaletteData_Blend BlendPaletteUnfaded
#define PaletteData_CommitFadedBuffers sub_0200372C
#define PaletteData_LoadBuffer PaletteData_LoadPalette
#define PaletteData_LoadBufferFromFileStart PaletteData_LoadNarc
#define SysTask_Start SysTask_CreateOnMainQueue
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
void MailViewer_InitBackgrounds(MailViewerApp *mailViewerApp);
void MailViewer_TeardownBgs(MailViewerApp *mailViewerApp);
void MailViewer_DrawMail(MailViewerApp *mailViewerApp);
void MailViewer_FreeAssets(MailViewerApp *mailViewerApp);
void MailViewer_AddWindows(MailViewerApp *mailViewerApp);
void MailViewer_RemoveWindows(MailViewerApp *mailViewerApp);
void MailViewer_PrintText(MailViewerApp *mailViewerApp);
void MailViewer_InitSprites(MailViewerApp *mailViewerApp);
void MailViewer_FreeSprites(MailViewerApp *mailViewerApp);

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

void MailViewer_SetVRAMBanks(void);

void MailViewer_InitBackgrounds(MailViewerApp *mailViewerApp);

void MailViewer_TeardownBgs(MailViewerApp *mailViewerApp);

void MailViewer_DrawMail(MailViewerApp *mailViewerApp)
{
    NNSG2dCharacterData *charData;
    NNSG2dPaletteData *plttData;
    int tilesNarcIndex = grass_mail_tiles_NCGR + mailViewerApp->args->mailType;
    int screenDataNarcIndex = grass_mail_NSCR + mailViewerApp->args->mailType;
    int plttNarcIndex = grass_mail_tiles_NCLR + mailViewerApp->args->mailType;
    NARC *narc = NARC_ctor(NARC_INDEX_GRAPHIC__MAIL_GRA, mailViewerApp->heapID);

    LoadStandardWindowGraphics(mailViewerApp->bgConfig, BG_LAYER_MAIN_0, 1, 5, STANDARD_WINDOW_SYSTEM, mailViewerApp->heapID);
    LoadMessageBoxGraphics(mailViewerApp->bgConfig, BG_LAYER_MAIN_0, 1 + STANDARD_WINDOW_TILE_COUNT, 6, mailViewerApp->frame, mailViewerApp->heapID);

    u32 size = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__MAIL_GRA, tilesNarcIndex);
    void *narcMemberBuffer = Heap_AllocAtEnd(mailViewerApp->heapID, size);
    NARC_ReadWholeMember(narc, tilesNarcIndex, (void *)narcMemberBuffer);

    NNS_G2dGetUnpackedCharacterData(narcMemberBuffer, &charData);
    Bg_LoadTiles(mailViewerApp->bgConfig, BG_LAYER_MAIN_1, charData->pRawData, charData->szByte, 0);
    Bg_LoadTiles(mailViewerApp->bgConfig, BG_LAYER_SUB_0, charData->pRawData, charData->szByte, 0);
    Heap_Free(narcMemberBuffer);

    size = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__MAIL_GRA, plttNarcIndex);
    narcMemberBuffer = Heap_AllocAtEnd(mailViewerApp->heapID, size);
    NARC_ReadWholeMember(narc, plttNarcIndex, (void *)narcMemberBuffer);

    NNS_G2dGetUnpackedPaletteData(narcMemberBuffer, &plttData);
    Bg_LoadPalette(BG_LAYER_SUB_0, plttData->pRawData, plttData->szByte, 0);

    mailViewerApp->paletteData = PaletteData_New(mailViewerApp->heapID);

    PaletteData_AllocBuffer(mailViewerApp->paletteData, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES * 7, mailViewerApp->heapID);
    PaletteData_AllocBuffer(mailViewerApp->paletteData, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 3, mailViewerApp->heapID);
    PaletteData_LoadBuffer(mailViewerApp->paletteData, plttData->pRawData, PLTTBUF_MAIN_BG, 0, PALETTE_SIZE_BYTES * 3);

    if (mailViewerApp->mode == MAIL_VIEWER_MODE_WRITE) {
        PaletteData_LoadBuffer(mailViewerApp->paletteData, &((u16 *)plttData->pRawData)[PLTT_DEST(3)], PLTTBUF_MAIN_BG, PLTT_DEST(1), PALETTE_SIZE_BYTES);
    }

    PaletteData_LoadBufferFromFileStart(mailViewerApp->paletteData, NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, shared_pals_NCLR, mailViewerApp->heapID, PLTTBUF_MAIN_OBJ, PALETTE_SIZE_BYTES * 3, PLTT_DEST(0));
    PaletteData_LoadBufferFromFileStart(mailViewerApp->paletteData, NARC_INDEX_GRAPHIC__PL_FONT, font_NCLR, mailViewerApp->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(3));
    PaletteData_LoadBufferFromFileStart(mailViewerApp->paletteData, NARC_INDEX_GRAPHIC__PL_FONT, screen_indicators_NCLR, mailViewerApp->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(4));
    PaletteData_LoadBufferFromFileStart(mailViewerApp->paletteData, NARC_INDEX_GRAPHIC__PL_WINFRAME, standard_system_NCLR, mailViewerApp->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(5));
    PaletteData_LoadBufferFromFileStart(mailViewerApp->paletteData, NARC_INDEX_GRAPHIC__PL_WINFRAME, message_box_00_NCLR + mailViewerApp->frame, mailViewerApp->heapID, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(6));
    PaletteData_Blend(mailViewerApp->paletteData, PLTTBUF_MAIN_BG, 0, PALETTE_SIZE * 7, 16, COLOR_BLACK);
    PaletteData_Blend(mailViewerApp->paletteData, PLTTBUF_MAIN_OBJ, 0, PALETTE_SIZE * 3, 16, COLOR_BLACK);
    PaletteData_SetAutoTransparent(mailViewerApp->paletteData, TRUE);
    PaletteData_CommitFadedBuffers(mailViewerApp->paletteData);
    Heap_Free(narcMemberBuffer);

    size = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__MAIL_GRA, screenDataNarcIndex);
    mailViewerApp->backgroundNSCRBuffer = Heap_Alloc(mailViewerApp->heapID, size);
    NARC_ReadWholeMember(narc, screenDataNarcIndex, (void *)mailViewerApp->backgroundNSCRBuffer);
    NNS_G2dGetUnpackedScreenData(mailViewerApp->backgroundNSCRBuffer, &mailViewerApp->backgroundScreenData);

    size = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__MAIL_GRA, interface_NSCR);
    mailViewerApp->interfaceNSCRBuffer = Heap_Alloc(mailViewerApp->heapID, size);
    NARC_ReadWholeMember(narc, interface_NSCR, (void *)mailViewerApp->interfaceNSCRBuffer);
    NNS_G2dGetUnpackedScreenData(mailViewerApp->interfaceNSCRBuffer, &mailViewerApp->interfaceScreenData);

    NARC_dtor(narc);
    Bg_FillTilemapRect(mailViewerApp->bgConfig, BG_LAYER_SUB_0, TILEMAP_PALETTE_SHIFT(2) | 1, 0, 0, SCREEN_WIDTH_TILES, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_CopyToTilemapRect(mailViewerApp->bgConfig, BG_LAYER_MAIN_3, 0, 0, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES, mailViewerApp->backgroundScreenData->rawData, 0, 0, mailViewerApp->backgroundScreenData->screenWidth / TILE_WIDTH_PIXELS, mailViewerApp->backgroundScreenData->screenHeight / TILE_HEIGHT_PIXELS);
    Bg_ScheduleTilemapTransfer(mailViewerApp->bgConfig, BG_LAYER_MAIN_3);
    Bg_ScheduleTilemapTransfer(mailViewerApp->bgConfig, BG_LAYER_SUB_0);

    if (mailViewerApp->mode == MAIL_VIEWER_MODE_WRITE) {
        Bg_CopyToTilemapRect(mailViewerApp->bgConfig, BG_LAYER_MAIN_2, 0, 0, SCREEN_WIDTH_TILES, SCREEN_HEIGHT_TILES, mailViewerApp->interfaceScreenData->rawData, 0, 0, mailViewerApp->interfaceScreenData->screenWidth / TILE_WIDTH_PIXELS, mailViewerApp->interfaceScreenData->screenHeight / TILE_HEIGHT_PIXELS);
        Bg_ScheduleTilemapTransfer(mailViewerApp->bgConfig, BG_LAYER_MAIN_2);

        mailViewerApp->blendFraction = 0;
        mailViewerApp->blendDirection = 0;

        SysTask_Start(MailViewer_SelectedGlowEffectTask, mailViewerApp, 0);
    }
}

void MailViewer_FreeAssets(MailViewerApp *mailViewerApp);

void MailViewer_AddWindows(MailViewerApp *mailViewerApp);

void MailViewer_RemoveWindows(MailViewerApp *mailViewerApp);

void MailViewer_PrintText(MailViewerApp *mailViewerApp);

void MailViewer_InitSprites(MailViewerApp *mailViewerApp);

void MailViewer_FreeSprites(MailViewerApp *mailViewerApp);

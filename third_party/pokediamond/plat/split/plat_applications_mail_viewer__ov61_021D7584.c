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

BOOL MailViewer_AreSentencesEmpty(MailViewerApp *mailViewerApp)
{
    for (int i = 0; i < MAIL_MAX_SENTENCES; i++) {
        if (EasyChatSentence_IsValid(&mailViewerApp->args->sentences[i])) {
            return FALSE;
        }
    }

    return TRUE;
}

BOOL MailViewer_HandleInput_Read(MailViewerApp *unused)
{
    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);
        return TRUE;
    }

    return FALSE;
}

BOOL MailViewer_HandleInput_Write(MailViewerApp *mailViewerApp)
{
    BOOL selectionChanged = FALSE;

    if (JOY_NEW(PAD_BUTTON_A)) {
        if (mailViewerApp->verticalSelectionIndex == SELECTION_INDEX_CONFIRM_CANCEL) {
            if (mailViewerApp->horizontalSelectionIndex == 0) {
                if (MailViewer_AreSentencesEmpty(mailViewerApp)) {
                    Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                    mailViewerApp->mode = MAIL_VIEWER_MODE_CONFIRM_EMPTY;
                    return FALSE;
                } else {
                    mailViewerApp->args->result = MAIL_VIEWER_RESULT_CONFIRM;
                    Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);
                }
            } else {
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                mailViewerApp->mode = MAIL_VIEWER_MODE_CANCEL;
                return FALSE;
            }

            mailViewerApp->args->sentenceIndex = mailViewerApp->args->horizontalSelectionIndex = 0;
        } else {
            mailViewerApp->args->result = mailViewerApp->args->sentenceIndex = mailViewerApp->verticalSelectionIndex;
            mailViewerApp->args->horizontalSelectionIndex = mailViewerApp->horizontalSelectionIndex;
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        }

        return TRUE;
    } else if (JOY_NEW(PAD_BUTTON_B)) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        mailViewerApp->mode = MAIL_VIEWER_MODE_CANCEL;
        return FALSE;
    }

    if (JOY_NEW(PAD_BUTTON_START)) {
        mailViewerApp->verticalSelectionIndex = SELECTION_INDEX_CONFIRM_CANCEL;
        mailViewerApp->horizontalSelectionIndex = 0;
        selectionChanged = TRUE;
    } else if (JOY_NEW(PAD_KEY_DOWN)) {
        mailViewerApp->verticalSelectionIndex = (mailViewerApp->verticalSelectionIndex + 1) % VERTICAL_SELECTION_INDEX_COUNT;
        selectionChanged = TRUE;
    } else if (JOY_NEW(PAD_KEY_UP)) {
        mailViewerApp->verticalSelectionIndex = (mailViewerApp->verticalSelectionIndex + VERTICAL_SELECTION_INDEX_COUNT - 1) % VERTICAL_SELECTION_INDEX_COUNT;
        selectionChanged = TRUE;
    } else if (JOY_NEW(PAD_KEY_RIGHT | PAD_KEY_LEFT)) {
        if (mailViewerApp->verticalSelectionIndex == SELECTION_INDEX_CONFIRM_CANCEL) {
            mailViewerApp->horizontalSelectionIndex ^= 1;
            selectionChanged = TRUE;
        }
    } else {
        return FALSE;
    }

    if (!selectionChanged) {
        return FALSE;
    }

    Sound_PlayEffect(SE_CONFIRM_sseq_3);

    if (mailViewerApp->verticalSelectionIndex == SELECTION_INDEX_CONFIRM_CANCEL) {
        mailViewerApp->blendIndex = mailViewerApp->verticalSelectionIndex + mailViewerApp->horizontalSelectionIndex;
    } else {
        mailViewerApp->blendIndex = mailViewerApp->verticalSelectionIndex;
    }

    return FALSE;
}

BOOL MailViewer_HandleConfirmEmpty(MailViewerApp *mailViewerApp)
{
    switch (mailViewerApp->subState) {
    case 0:
        Window_DrawMessageBoxWithScrollCursor(&mailViewerApp->windows[MAIL_VIEWER_WINDOW_MESSAGE], TRUE, 1 + STANDARD_WINDOW_TILE_COUNT, 6);
        Window_FillTilemap(&(mailViewerApp->windows[MAIL_VIEWER_WINDOW_MESSAGE]), PIXEL_FILL(15));

        String *string = String_Init(38 * 2, mailViewerApp->heapID);

        MessageLoader_GetString(mailViewerApp->loader, Mail_Text_EnterPhraseOrWord, string);
        Text_AddPrinterWithParamsAndColor(&mailViewerApp->windows[MAIL_VIEWER_WINDOW_MESSAGE], FONT_MESSAGE, string, 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 15), NULL);
        String_Free(string);
        break;
    case 1:
        if (!JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            return FALSE;
        }

        Window_EraseMessageBox(&mailViewerApp->windows[MAIL_VIEWER_WINDOW_MESSAGE], TRUE);
        Window_ClearAndCopyToVRAM(&mailViewerApp->windows[MAIL_VIEWER_WINDOW_MESSAGE]);

        mailViewerApp->subState = 0;
        mailViewerApp->mode = mailViewerApp->initialMode;

        return FALSE;
    }

    mailViewerApp->subState++;
    return FALSE;
}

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

void MailViewer_DrawMail(MailViewerApp *mailViewerApp);

void MailViewer_FreeAssets(MailViewerApp *mailViewerApp);

void MailViewer_AddWindows(MailViewerApp *mailViewerApp);

void MailViewer_RemoveWindows(MailViewerApp *mailViewerApp);

void MailViewer_PrintText(MailViewerApp *mailViewerApp);

void MailViewer_InitSprites(MailViewerApp *mailViewerApp);

void MailViewer_FreeSprites(MailViewerApp *mailViewerApp);

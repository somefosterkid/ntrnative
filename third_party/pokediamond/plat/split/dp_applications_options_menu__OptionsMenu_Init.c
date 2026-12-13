#include "pch/global_pch.h"
#include "applications/options_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "constants/narc.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "vram_transfer.h"

#include "res/graphics/options_menu/config_gra.naix"
#include "res/text/bank/options_menu.h"

#define MENU_TITLE_BASE_TILE      10
#define MENU_TITLE_WIDTH          12
#define MENU_TITLE_HEIGHT         2
#define ENTRIES_BASE_TILE         (MENU_TITLE_BASE_TILE + MENU_TITLE_WIDTH * MENU_TITLE_HEIGHT)
#define ENTRIES_WIDTH             30
#define ENTRIES_HEIGHT            14
#define DESCRIPTION_BASE_TILE     (ENTRIES_BASE_TILE + ENTRIES_WIDTH * ENTRIES_HEIGHT)
#define DESCRIPTION_WIDTH         27
#define DESCRIPTION_HEIGHT        4
#define STANDARD_WINDOW_BASE_TILE (DESCRIPTION_BASE_TILE + DESCRIPTION_WIDTH * DESCRIPTION_HEIGHT)
#define MESSAGE_BOX_BASE_TILE     (STANDARD_WINDOW_BASE_TILE + 9)
#define CONFIRMATION_BASE_TILE    (MESSAGE_BOX_BASE_TILE + 30)

#define CHOICES_X     (12 * 8 + 4)
#define CHOICES_WIDTH (48 * 8)

#define SINGLE_ENTRY_HEIGHT 16
#define FIRST_ENTRY_OFFSET  24

#define NUM_WINDOWS      3
#define NUM_BG_TEMPLATES 5

#define HEAP_ALLOCATION_SIZE 0x10000

enum OptionsMenuEntryID {
    ENTRY_TEXT_SPEED = 0,
    ENTRY_BATTLE_SCENE,
    ENTRY_BATTLE_STYLE,
    ENTRY_SOUND_MODE,
    ENTRY_BUTTON_MODE,
    ENTRY_MESSAGE_BOX_FRAME,
    ENTRY_CLOSE,

    MAX_ENTRIES,
};

typedef struct OptionsMenuEntry {
    u16 numChoices;
    u16 selected;
    String *choices[20];
} OptionsMenuEntry;

typedef struct OptionsMenuData {
    enum HeapID heapID;
    int state;
    int subState;
    int dummy0C;
    u32 saveSelections : 2;
    u32 cursor : 3;
    u32 dummy10_5 : 16;
    u32 redrawMessageBox : 1;
    u32 dummy10_22 : 10;
    BgConfig *bgConfig;
    OptionsMenu options;
    Options *saveOptions;
    MessageLoader *msgLoader;
    void *nscrBuffer;
    NNSG2dScreenData *tilemapData;

    union {
        Window asArray[NUM_WINDOWS];
        struct {
            Window title;
            Window entries;
            Window description;
        };
    } windows;

    union {
        OptionsMenuEntry asArray[MAX_ENTRIES];
        struct {
            OptionsMenuEntry textSpeed;
            OptionsMenuEntry battleScene;
            OptionsMenuEntry battleStyle;
            OptionsMenuEntry soundMode;
            OptionsMenuEntry buttonMode;
            OptionsMenuEntry messageBoxStyle;
            OptionsMenuEntry close;
        };
    } entries;

    u32 textPrinter;
    void *dummy2AC;
    void *dummy2B0;
} OptionsMenuData;

void OptionsMenuVBlank(void *data);

int SetupMenuVisuals(OptionsMenuData *menuData);
void SetVRAMBanks(void);
void ov60_021D7990(OptionsMenuData *menuData);
void LoadBgTiles(OptionsMenuData *menuData);
void SetupWindows(OptionsMenuData *menuData);

void PrintTitleAndEntries(OptionsMenuData *param0);
void PrintEntryChoices(OptionsMenuData *menuData, u16 entry);
void PrintEntryDescription(OptionsMenuData *menuData, u16 entry, BOOL scheduleVRAMCopy);
void PlatPrintBankEntryAsDescription(OptionsMenuData *menuData, u16 entry, BOOL scheduleVRAMCopy);
BOOL IsTextPrinterDone(const OptionsMenuData *menuData);
void LoadAllEntryChoices(OptionsMenuData *menuData);

BOOL ChangesWereMade(OptionsMenuData *menuData);
void DrawConfirmationPrompt(OptionsMenuData *menuData);

void PrintBankEntryAsDescription(OptionsMenuData *menuData);
u32 ProcessConfirmationInput(OptionsMenuData *menuData);

int TeardownMenuData(OptionsMenuData *menuData);
void TeardownBgs(OptionsMenuData *menuData);
void TeardownTilemaps(OptionsMenuData *menuData);
void TeardownWindows(OptionsMenuData *menuData);

BOOL OptionsMenu_Init(ApplicationManager *appMan, int *state)
{
    OptionsMenuData *menuData = NULL;
    Options *options = ApplicationManager_Args(appMan);

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_OPTIONS_MENU, HEAP_ALLOCATION_SIZE);

    menuData = ApplicationManager_NewData(appMan, sizeof(OptionsMenuData), HEAP_ID_OPTIONS_MENU);
    memset(menuData, 0, sizeof(OptionsMenuData));

    menuData->options.textSpeed = Options_TextSpeed(options);
    menuData->options.battleScene = Options_BattleScene(options);
    menuData->options.battleStyle = Options_BattleStyle(options);
    menuData->options.soundMode = Options_SoundMode(options);
    menuData->options.buttonMode = Options_ButtonMode(options);
    menuData->options.messageBoxStyle = Options_Frame(options);
    menuData->heapID = HEAP_ID_OPTIONS_MENU;
    menuData->saveOptions = options;

    return TRUE;
}

BOOL OptionsMenu_Exit(ApplicationManager *appMan, int *state)
{
    OptionsMenuData *menuData = ApplicationManager_Data(appMan);

    if (menuData->saveSelections == 1) {
        menuData->options.textSpeed = menuData->entries.textSpeed.selected;
        menuData->options.battleScene = menuData->entries.battleScene.selected;
        menuData->options.battleStyle = menuData->entries.battleStyle.selected;
        menuData->options.soundMode = menuData->entries.soundMode.selected;
        menuData->options.buttonMode = menuData->entries.buttonMode.selected;
        menuData->options.messageBoxStyle = menuData->entries.messageBoxStyle.selected;

        Options_SetTextSpeed(menuData->saveOptions, menuData->options.textSpeed);
        Options_SetBattleScene(menuData->saveOptions, menuData->options.battleScene);
        Options_SetBattleStyle(menuData->saveOptions, menuData->options.battleStyle);
        Options_SetSoundMode(menuData->saveOptions, menuData->options.soundMode);
        Options_SetButtonMode(menuData->saveOptions, menuData->options.buttonMode);
        Options_SetFrame(menuData->saveOptions, menuData->options.messageBoxStyle);
    } else if (menuData->saveSelections == 2) {
        Sound_SetPlaybackMode(menuData->options.soundMode);
        Options_SetSystemButtonMode(NULL, menuData->options.buttonMode);
    }

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(menuData->heapID);

    return TRUE;
}

enum OptonsMenuState {
    STATE_SETUP_MENU_VISUALS = 0,
    STATE_WAIT_FOR_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_WAIT_FOR_FADE_OUT,
    STATE_TEARDOWN,
};

BOOL OptionsMenu_Main(ApplicationManager *appMan, int *state)
{
    OptionsMenuData *menuData = ApplicationManager_Data(appMan);

    switch (menuData->state) {
    case STATE_SETUP_MENU_VISUALS:
        if (!SetupMenuVisuals(menuData)) {
            return FALSE;
        }

        menuData->dummy0C = 0;
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, menuData->heapID);
        break;

    case STATE_WAIT_FOR_FADE_IN:
        if (!IsScreenFadeDone()) {
            return FALSE;
        }
        break;

    case STATE_HANDLE_INPUT:
        if (JOY_NEW(PAD_BUTTON_A) && menuData->cursor == ENTRY_CLOSE) {
            Sound_PlayEffect(SEQ_SE_DP_SAVE_sseq);
            menuData->saveSelections = 1;
        } else if (JOY_NEW(PAD_BUTTON_B)) {
            menuData->saveSelections = 2;
        }

        if (menuData->saveSelections) {
            menuData->dummy0C = 0;
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, menuData->heapID);
            break;
        }

        PrintBankEntryAsDescription(menuData);
        return FALSE;

    case STATE_WAIT_FOR_FADE_OUT:
        if (!IsScreenFadeDone()) {
            return FALSE;
        }
        break;

    case STATE_TEARDOWN:
        if (!TeardownMenuData(menuData)) {
            return FALSE;
        }

        return TRUE;
    }

    menuData->state++;
    return FALSE;
}

void SetVRAMBanks();

void OptionsMenuVBlank(void *data);

int SetupMenuVisuals(OptionsMenuData *menuData);

int TeardownMenuData(OptionsMenuData *menuData);

void ov60_021D7990(OptionsMenuData *menuData);

void TeardownBgs(OptionsMenuData *menuData);

void LoadBgTiles(OptionsMenuData *menuData);

void TeardownTilemaps(OptionsMenuData *menuData);

void SetupWindows(OptionsMenuData *menuData);

void TeardownWindows(OptionsMenuData *menuData);

extern const u8 sEntryLabels[MAX_ENTRIES];

void PrintTitleAndEntries(OptionsMenuData *menuData);

extern const int sNumChoicesPerEntry[MAX_ENTRIES];

extern const u8 sFirstChoicePerEntry[MAX_ENTRIES];

void LoadAllEntryChoices(OptionsMenuData *menuData);

extern const s8 sEntryXOffsets[7];

void PrintEntryChoices(OptionsMenuData *menuData, u16 entry);

void PlatPrintBankEntryAsDescription(OptionsMenuData *menuData, u16 entry, BOOL scheduleVRAMCopy);

BOOL IsTextPrinterDone(const OptionsMenuData *menuData);

void PrintBankEntryAsDescription(OptionsMenuData *menuData);

BOOL ChangesWereMade(OptionsMenuData *menuData);

extern const WindowTemplate sConfirmationWindowTemplate;

void DrawConfirmationPrompt(OptionsMenuData *menuData);

u32 ProcessConfirmationInput(OptionsMenuData *menuData);

extern const u8 sEntryDescriptions[MAX_ENTRIES];

void PrintEntryDescription(OptionsMenuData *menuData, u16 entry, BOOL scheduleVRAMCopy);

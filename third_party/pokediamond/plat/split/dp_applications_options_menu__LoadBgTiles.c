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

BOOL OptionsMenu_Init(ApplicationManager *appMan, int *state);

BOOL OptionsMenu_Exit(ApplicationManager *appMan, int *state);

enum OptonsMenuState {
    STATE_SETUP_MENU_VISUALS = 0,
    STATE_WAIT_FOR_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_WAIT_FOR_FADE_OUT,
    STATE_TEARDOWN,
};

BOOL OptionsMenu_Main(ApplicationManager *appMan, int *state);

void SetVRAMBanks();

void OptionsMenuVBlank(void *data);

int SetupMenuVisuals(OptionsMenuData *menuData);

int TeardownMenuData(OptionsMenuData *menuData);

void ov60_021D7990(OptionsMenuData *menuData);

void TeardownBgs(OptionsMenuData *menuData);

void LoadBgTiles(OptionsMenuData *menuData)
{
    NNSG2dCharacterData *cursorTiles;
    NNSG2dPaletteData *cursorPalette;

    NARC *narc = NARC_ctor(NARC_INDEX_GRAPHIC__CONFIG_GRA, menuData->heapID);

    u32 memberSize = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__CONFIG_GRA, tiles_NCGR);
    void *memberBuffer = Heap_AllocAtEnd(menuData->heapID, memberSize);
    NARC_ReadWholeMember(narc, tiles_NCGR, memberBuffer);
    NNS_G2dGetUnpackedCharacterData(memberBuffer, &cursorTiles);
    Bg_LoadTiles(menuData->bgConfig, BG_LAYER_MAIN_0, cursorTiles->pRawData, cursorTiles->szByte, 0);
    Bg_LoadTiles(menuData->bgConfig, BG_LAYER_SUB_0, cursorTiles->pRawData, cursorTiles->szByte, 0);
    Heap_Free(memberBuffer);

    memberSize = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__CONFIG_GRA, tiles_NCLR);
    memberBuffer = Heap_AllocAtEnd(menuData->heapID, memberSize);
    NARC_ReadWholeMember(narc, tiles_NCLR, memberBuffer);
    NNS_G2dGetUnpackedPaletteData(memberBuffer, &cursorPalette);
    Bg_LoadPalette(BG_LAYER_MAIN_0, cursorPalette->pRawData, PALETTE_SIZE_BYTES, 0);
    Bg_LoadPalette(BG_LAYER_SUB_0, cursorPalette->pRawData, PALETTE_SIZE_BYTES, 0);
    Heap_Free(memberBuffer);

    memberSize = NARC_GetMemberSizeByIndexPair(NARC_INDEX_GRAPHIC__CONFIG_GRA, tilemap_bin);
    menuData->nscrBuffer = Heap_Alloc(menuData->heapID, memberSize);
    NARC_ReadWholeMember(narc, tilemap_bin, menuData->nscrBuffer);
    NNS_G2dGetUnpackedScreenData(menuData->nscrBuffer, &(menuData->tilemapData));

    NARC_dtor(narc);

    Bg_FillTilemapRect(menuData->bgConfig,
        BG_LAYER_MAIN_2,
        1,
        0,
        0,
        32,
        32,
        TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(menuData->bgConfig,
        BG_LAYER_SUB_0,
        1,
        0,
        0,
        32,
        32,
        TILEMAP_FILL_VAL_INCLUDES_PALETTE);

    Bg_CopyRectToTilemapRect(menuData->bgConfig,
        BG_LAYER_MAIN_0,
        0,
        0,
        32,
        2,
        menuData->tilemapData->rawData,
        0,
        0,
        menuData->tilemapData->screenWidth / 8,
        menuData->tilemapData->screenHeight / 8);

    Bg_SetOffset(menuData->bgConfig, BG_LAYER_MAIN_0, BG_OFFSET_UPDATE_SET_Y, -FIRST_ENTRY_OFFSET);
    Bg_ScheduleTilemapTransfer(menuData->bgConfig, BG_LAYER_MAIN_2);
    Bg_ScheduleTilemapTransfer(menuData->bgConfig, BG_LAYER_MAIN_0);
    Bg_ScheduleTilemapTransfer(menuData->bgConfig, BG_LAYER_SUB_0);
}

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

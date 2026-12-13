#include "applications/frontier/tower_records.h"

#include "nitro/misc.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle_tower.h"

#include "struct_defs/battle_frontier.h"

#include "battle_frontier_save.h"
#include "battle_tower_modes.h"
#include "battle_tower_save.h"
#include "bg_window.h"
#include "easy_chat_sentence.h"
#include "font.h"
#include "game_options.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "render_oam.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/graphics/frontier/tower/records.naix"
#include "res/graphics/sprite_templates/tower_records.h"
#include "res/text/bank/battle_tower_records_app.h"

#define WINDOW_RESULTS_HEADER       0
#define WINDOW_RESULTS_FIRST_LABEL  1
#define WINDOW_RESULTS_FIRST_VALUE  2
#define WINDOW_RESULTS_SECOND_LABEL 3
#define WINDOW_RESULTS_SECOND_VALUE 4
#define NUM_WINDOWS_RESULTS_SCREEN  5

#define WINDOW_RANKINGS_HEADER      0
#define WINDOW_RANKINGS_LIST        1
#define WINDOW_RANKINGS_MESSAGE     2
#define NUM_WINDOWS_RANKINGS_SCREEN 3

#define TRAINERS_PER_ROW    3
#define RANKING_SCREEN_ROWS (BATTLE_TOWER_MAX_SAVED_WIFI_PLAYERS / TRAINERS_PER_ROW)

typedef struct BattleTowerRecordsAppStringManager {
    MessageLoader *msgLoader;
    StringTemplate *strTemplate;
    String *string;
    String *cancelStr;
    String *headerStr;
    String *unused;
    String *countryAndCityStr;
    String *countryStr;
    String *noCountryStr;
    String *resultStrs[6];
    String *defaultNames[2];
} BattleTowerRecordsAppStringManager;

typedef struct BattleTowerRecordsWifiTrainer {
    String *name;
    u8 anonNameIdx;
    u8 country;
    u8 region;
    u8 useDefaultName;
    EasyChatSentence message;
} BattleTowerRecordsWifiTrainer;

typedef struct BattleTowerRecordsApp {
    enum HeapID heapID;
    int subState;
    u16 isRankingsScreen;
    u8 resultsType;
    u8 selectedRow;
    u8 selectedCol;
    u8 showTrainerMessage;
    u8 topRowIndex;
    u8 cursorRow;
    BgConfig *bgConfig;
    u32 unused;
    Options *options;
    BattleFrontierSave *frontier;
    WifiBattleTowerRecord *towerRecord;
    WifiBattleTowerDownloadData *downloadData;
    BattleTowerRecordsAppStringManager strMan;
    Window windows[MATH_MAX(NUM_WINDOWS_RANKINGS_SCREEN, NUM_WINDOWS_RESULTS_SCREEN)];
    BattleTowerRecordsWifiTrainer wifiTrainers[BATTLE_TOWER_MAX_SAVED_WIFI_PLAYERS];
    SpriteSystem *spriteSys;
    SpriteManager *spriteMan;
    Sprite *sprites[4];
} BattleTowerRecordsApp;

BOOL LoadAssets(BattleTowerRecordsApp *app);
BOOL FreeAssets(BattleTowerRecordsApp *app);
void SetGXBanks(void);
void VBlankCallback(void *data);
BOOL CheckIfAOrBPressed(BattleTowerRecordsApp *app);
BOOL ProcessRankScreenInput(BattleTowerRecordsApp *app);
void InitBackgrounds(BattleTowerRecordsApp *app);
void FreeBackgrounds(BattleTowerRecordsApp *app);
void LoadBackgrounds(BattleTowerRecordsApp *app);
void InitWindows(BattleTowerRecordsApp *app);
void FreeWindows(BattleTowerRecordsApp *app);
void InitMessages(BattleTowerRecordsApp *app);
void FreeMessages(BattleTowerRecordsApp *app);
void PrintRecordsScreen(BattleTowerRecordsApp *app);
void LoadWifiTrainersInfo(BattleTowerRecordsApp *app);
void FreeWifiTrainerNames(BattleTowerRecordsApp *app);
void PrintRankingScreen(BattleTowerRecordsApp *app);
void PrintWifiTrainersList(BattleTowerRecordsWifiTrainer *app, Window *window, String *cancelStr, u8 topRow, u8 unused, u8 unused2);
void PrintSelectedWifiTrainersHomeCountry(BattleTowerRecordsApp *app);
void PrintSelectedWifiTrainersMessage(BattleTowerRecordsApp *app);
void ClearMessageText(BattleTowerRecordsApp *app);
void InitSpriteSystem(BattleTowerRecordsApp *app);
void FreeSpriteSystem(BattleTowerRecordsApp *app);
void DrawSprites(BattleTowerRecordsApp *app);
void TransferSpriteSystemOam(void);
void LoadSprites(BattleTowerRecordsApp *app);
void DeleteSprites(BattleTowerRecordsApp *app);
void UpdateSpriteAnimations(BattleTowerRecordsApp *app, BOOL cancelSelected);
void UpdateSpritePositions(BattleTowerRecordsApp *app, u8 selectedRow, u8 cursorCol, u8 cursorRow);

int BattleTowerRecordsApp_Init(ApplicationManager *appMan, int *state);

int BattleTowerRecordsApp_Free(ApplicationManager *appMan, int *state);

int BattleTowerRecordsApp_Main(ApplicationManager *appMan, int *state);

BOOL LoadAssets(BattleTowerRecordsApp *app);

BOOL FreeAssets(BattleTowerRecordsApp *app);

void SetGXBanks(void);

void VBlankCallback(void *data);

BOOL CheckIfAOrBPressed(BattleTowerRecordsApp *app);

static inline u8 ProcessUpButton(BattleTowerRecordsApp *app)
{
    if (app->selectedRow == 0) {
        return FALSE;
    }

    --app->selectedRow;

    if (app->cursorRow == 0) {
        --app->topRowIndex;
        return TRUE;
    }

    --app->cursorRow;
    return TRUE;
}

static inline u8 ProcessDownButton(BattleTowerRecordsApp *app)
{
    if (app->selectedRow >= RANKING_SCREEN_ROWS) {
        return FALSE;
    }

    ++app->selectedRow;

    if (app->cursorRow > 1) {
        ++app->topRowIndex;
        return TRUE;
    }

    ++app->cursorRow;
    return TRUE;
}

BOOL ProcessRankScreenInput(BattleTowerRecordsApp *app);

void InitBackgrounds(BattleTowerRecordsApp *app)
{
    app->bgConfig = BgConfig_New(app->heapID);

    GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_0,
        GX_BG0_AS_2D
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
            .charBase = GX_BG_CHARBASE_0x00000,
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
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    int bgLayer = BG_LAYER_MAIN_0;
    for (int i = 0; i < 2 + app->isRankingsScreen; i++) {
        Bg_InitFromTemplate(app->bgConfig, bgLayer, &bgTemplates[i], BG_TYPE_STATIC);
        Bg_ClearTilemap(app->bgConfig, bgLayer);
        bgLayer++;
    }
    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, app->heapID);

    if (app->isRankingsScreen) {
        Bg_ClearTilesRange(BG_LAYER_MAIN_2, 32, 0, app->heapID);
    }
}

void FreeBackgrounds(BattleTowerRecordsApp *app)
{
    int bgLayer = BG_LAYER_MAIN_0;
    for (int i = 0; i < 2 + app->isRankingsScreen; i++) {
        Bg_FreeTilemapBuffer(app->bgConfig, bgLayer++);
    }

    Heap_Free(app->bgConfig);
}

void LoadBackgrounds(BattleTowerRecordsApp *app)
{
    NARC *narc = NARC_ctor(NARC_INDEX_GRAPHIC__BTOWER, app->heapID);
    App_LoadGraphicMember(app->bgConfig, app->heapID, narc, NARC_INDEX_GRAPHIC__BTOWER, records_tiles_NCGR, BG_LAYER_MAIN_1, GRAPHICSMEMBER_TILES, 0, 0);
    App_LoadGraphicMember(app->bgConfig, app->heapID, narc, NARC_INDEX_GRAPHIC__BTOWER, records_tiles_NCLR, BG_LAYER_MAIN_1, GRAPHICSMEMBER_PALETTE, PALETTE_SIZE_BYTES * 2, 0);

    int tilemapIdx;
    if (app->isRankingsScreen == TRUE) {
        tilemapIdx = records_ranks_NSCR;
    } else {
        if (app->resultsType == TOWER_RECORDS_RESULTS_WIFI) {
            tilemapIdx = records_wifi_NSCR;
        } else {
            tilemapIdx = records_solo_NSCR;
        }
    }

    App_LoadGraphicMember(app->bgConfig, app->heapID, narc, NARC_INDEX_GRAPHIC__BTOWER, tilemapIdx, BG_LAYER_MAIN_1, GRAPHICSMEMBER_TILEMAP, 0, 0);
    NARC_dtor(narc);
    Bg_ScheduleTilemapTransfer(app->bgConfig, BG_LAYER_MAIN_1);
}

void InitWindows(BattleTowerRecordsApp *app)
{
    static const WindowTemplate sResultsScreenWinTemplates[] = {
        [WINDOW_RESULTS_HEADER] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 4,
            .tilemapTop = 1,
            .width = 24,
            .height = 5,
            .palette = 2,
            .baseTile = 192,
        },
        [WINDOW_RESULTS_FIRST_LABEL] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 1,
            .tilemapTop = 9,
            .width = 8,
            .height = 5,
            .palette = 1,
            .baseTile = 312,
        },
        [WINDOW_RESULTS_FIRST_VALUE] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 1,
            .tilemapTop = 17,
            .width = 8,
            .height = 5,
            .palette = 1,
            .baseTile = 352,
        },
        [WINDOW_RESULTS_SECOND_LABEL] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 10,
            .tilemapTop = 9,
            .width = 21,
            .height = 5,
            .palette = 1,
            .baseTile = 392,
        },
        [WINDOW_RESULTS_SECOND_VALUE] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 10,
            .tilemapTop = 17,
            .width = 21,
            .height = 6,
            .palette = 1,
            .baseTile = 497,
        },
        // unused
        {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 3,
            .tilemapTop = 18,
            .width = 26,
            .height = 5,
            .palette = 2,
            .baseTile = 312,
        },
    };
    static const WindowTemplate sRankingScreenWinTemplates[] = {
        [WINDOW_RANKINGS_HEADER] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 4,
            .tilemapTop = 1,
            .width = 24,
            .height = 5,
            .palette = 2,
            .baseTile = 192,
        },
        [WINDOW_RANKINGS_LIST] = {
            .bgLayer = BG_LAYER_MAIN_2,
            .tilemapLeft = 3,
            .tilemapTop = 7,
            .width = 26,
            .height = 9,
            .palette = 1,
            .baseTile = 1,
        },
        [WINDOW_RANKINGS_MESSAGE] = {
            .bgLayer = BG_LAYER_MAIN_0,
            .tilemapLeft = 3,
            .tilemapTop = 18,
            .width = 26,
            .height = 5,
            .palette = 2,
            .baseTile = 312,
        },
    };

    if (app->isRankingsScreen == FALSE) {
        for (int i = 0; i < NUM_WINDOWS_RESULTS_SCREEN; i++) {
            Window_AddFromTemplate(app->bgConfig, &app->windows[i], &sResultsScreenWinTemplates[i]);
            Window_FillTilemap(&app->windows[i], PIXEL_FILL(0));
        }
    } else {
        for (int i = 0; i < NUM_WINDOWS_RANKINGS_SCREEN; i++) {
            Window_AddFromTemplate(app->bgConfig, &app->windows[i], &sRankingScreenWinTemplates[i]);
            Window_FillTilemap(&app->windows[i], PIXEL_FILL(0));
        }
    }

    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(2), app->heapID);
}

void FreeWindows(BattleTowerRecordsApp *app)
{
    int numWindows;
    if (app->isRankingsScreen == FALSE) {
        numWindows = NUM_WINDOWS_RESULTS_SCREEN;
    } else {
        numWindows = NUM_WINDOWS_RANKINGS_SCREEN;
    }

    for (int i = 0; i < numWindows; i++) {
        Window_ClearAndCopyToVRAM(&app->windows[i]);
        Window_Remove(&app->windows[i]);
    }
}

void InitMessages(BattleTowerRecordsApp *app);

void FreeMessages(BattleTowerRecordsApp *app);

void PrintLabeledWinStreak(BattleTowerRecordsApp *app, Window *window, u8 challengeMode, u8 statIndex, u8 yOffset);

void PrintRecordsScreen(BattleTowerRecordsApp *app);

void LoadWifiTrainersInfo(BattleTowerRecordsApp *app);

void FreeWifiTrainerNames(BattleTowerRecordsApp *app);

void PrintWifiTrainersList(BattleTowerRecordsWifiTrainer *app, Window *window, String *cancelStr, u8 topRow, u8 unused, u8 unused2);

void PrintRankingScreen(BattleTowerRecordsApp *app);

void PrintSelectedWifiTrainersHomeCountry(BattleTowerRecordsApp *app);

void PrintSelectedWifiTrainersMessage(BattleTowerRecordsApp *app);

void ClearMessageText(BattleTowerRecordsApp *app);

void InitSpriteSystem(BattleTowerRecordsApp *app);

void FreeSpriteSystem(BattleTowerRecordsApp *app);

void DrawSprites(BattleTowerRecordsApp *app);

void TransferSpriteSystemOam(void);

enum {
    SPRITE_TEMPLATE_CURSOR = 0,
    SPRITE_TEMPLATE_UNK,
    SPRITE_TEMPLATE_SCROLL_UP,
    SPRITE_TEMPLATE_SCROLL_DOWN,
    SPRITE_TEMPLATE_MAX,
};

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void LoadSprites(BattleTowerRecordsApp *app);

void DeleteSprites(BattleTowerRecordsApp *app);

void UpdateSpriteAnimations(BattleTowerRecordsApp *app, BOOL cancelSelected);

void UpdateSpritePositions(BattleTowerRecordsApp *app, u8 selectedRow, u8 cursorCol, u8 cursorRow);

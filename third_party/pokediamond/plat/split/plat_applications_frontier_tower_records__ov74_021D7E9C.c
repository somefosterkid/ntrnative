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

void InitBackgrounds(BattleTowerRecordsApp *app);

void FreeBackgrounds(BattleTowerRecordsApp *app);

void LoadBackgrounds(BattleTowerRecordsApp *app);

void InitWindows(BattleTowerRecordsApp *app);

void FreeWindows(BattleTowerRecordsApp *app);

void InitMessages(BattleTowerRecordsApp *app);

void FreeMessages(BattleTowerRecordsApp *app);

void PrintLabeledWinStreak(BattleTowerRecordsApp *app, Window *window, u8 challengeMode, u8 statIndex, u8 yOffset);

void PrintRecordsScreen(BattleTowerRecordsApp *app);

void LoadWifiTrainersInfo(BattleTowerRecordsApp *app)
{
    int i;
    WifiBattleTowerMatchCandidate *wifiTrainers = WifiBattleTowerDownloadData_AllocMatchList(app->downloadData, app->heapID);

    for (i = 0; i < BATTLE_TOWER_MAX_SAVED_WIFI_PLAYERS; i++) {
        BattleTowerRecordsWifiTrainer *trainer = &app->wifiTrainers[i];
        trainer->anonNameIdx = wifiTrainers[i].anonymousNameIdx;
        trainer->country = wifiTrainers[i].country;
        trainer->region = wifiTrainers[i].region;
        trainer->useDefaultName = wifiTrainers[i].isAnonymous;

        MI_CpuCopy8(&wifiTrainers[i].trainerKey, &trainer->message, 8);

        trainer->name = String_Init(8, app->heapID);

        if (trainer->useDefaultName) {
            String_Copy(trainer->name, app->strMan.defaultNames[trainer->anonNameIdx]);
        } else {
            String_CopyChars(trainer->name, wifiTrainers[i].trainerName);
        }
    }

    Heap_Free(wifiTrainers);
}

void FreeWifiTrainerNames(BattleTowerRecordsApp *app)
{
    for (int i = 0; i < BATTLE_TOWER_MAX_SAVED_WIFI_PLAYERS; i++) {
        String_Free(app->wifiTrainers[i].name);
    }
}

void PrintWifiTrainersList(BattleTowerRecordsWifiTrainer *app, Window *window, String *cancelStr, u8 topRow, u8 unused, u8 unused2)
{
    Window_FillTilemap(window, PIXEL_FILL(0));

    int row, col, offset, numRows, xOffset;
    if (topRow >= RANKING_SCREEN_ROWS - 2) {
        numRows = 2;
        xOffset = (40 - Font_CalcStringWidth(FONT_SYSTEM, cancelStr, 0)) / 2;
        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, cancelStr, 160 + xOffset, 52, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    } else {
        numRows = 3;
    }

    offset = topRow * TRAINERS_PER_ROW;
    for (row = 0; row < numRows; row++) {
        for (col = 0; col < TRAINERS_PER_ROW; col++) {
            BattleTowerRecordsWifiTrainer *trainer = &app[row * TRAINERS_PER_ROW + col + offset];
            u32 textColor = trainer->anonNameIdx ? TEXT_COLOR(11, 12, 0) : TEXT_COLOR(9, 10, 0);
            Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, trainer->name, col * 72, row * 24 + 4, TEXT_SPEED_NO_TRANSFER, textColor, NULL);
        }
    }

    Window_CopyToVRAM(window);
}

void PrintRankingScreen(BattleTowerRecordsApp *app)
{
    WifiBattleTowerIndices battleRoomInfo;
    WifiBattleTowerDownloadData_GetMatchIndices(app->downloadData, &battleRoomInfo);
    String_Clear(app->strMan.string);
    StringTemplate_SetNumber(app->strMan.strTemplate, 0, battleRoomInfo.rank, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(app->strMan.strTemplate, 1, battleRoomInfo.opponentIdx, 3, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_Format(app->strMan.strTemplate, app->strMan.string, app->strMan.headerStr);

    int xOffset = 192 - Font_CalcStringWidth(FONT_SYSTEM, app->strMan.string, 0);
    Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RANKINGS_HEADER], FONT_SYSTEM, app->strMan.string, xOffset / 2, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 2, 0), NULL);
    MessageLoader_GetString(app->strMan.msgLoader, 16 + app->resultsType, app->strMan.string);

    xOffset = 192 - Font_CalcStringWidth(FONT_SYSTEM, app->strMan.string, 0);
    Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RANKINGS_HEADER], FONT_SYSTEM, app->strMan.string, xOffset / 2, 20, TEXT_SPEED_INSTANT, TEXT_COLOR(15, 2, 0), NULL);
    PrintWifiTrainersList(app->wifiTrainers, &app->windows[WINDOW_RANKINGS_LIST], app->strMan.cancelStr, 0, 0, 0);
}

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

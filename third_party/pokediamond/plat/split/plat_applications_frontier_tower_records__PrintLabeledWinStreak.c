#include "pch/global_pch.h"
#define Font_CalcStringWidth sub_02002E14
#define GameRecords_GetRecordValue GameStats_GetCapped
#define MessageLoader_GetString ReadMsgDataIntoString
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetNumber BufferIntegerAsString
#define Text_AddPrinterWithParamsAndColor AddTextPrinterParameterized2
#define WifiBattleTowerRecord_UpdateBitFlag FrontierData_SetFlag
#define WifiBattleTowerRecord_UpdateRank FrontierData_SetField_0x3
#define Window_CopyToVRAM CopyWindowToVram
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
#include "game_records.h"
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

// D/P keeps the tower streaks in the game records (record id, current streak = id + 1), not in a frontier save
#define RECORD_TOWER_STREAK_SINGLE     0x35
#define RECORD_TOWER_STREAK_DOUBLE     0x37
#define RECORD_TOWER_STREAK_MULTI      0x39
#define RECORD_TOWER_STREAK_LINK_MULTI 0x3B
#define RECORD_TOWER_STREAK_WIFI       0x3D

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
void ov74_021D7784(void *data);
BOOL CheckIfAOrBPressed(BattleTowerRecordsApp *app);
BOOL ov74_021D77C4(BattleTowerRecordsApp *app);
BOOL ov74_021D78BC(BattleTowerRecordsApp *app);
BOOL ov74_021D78EC(BattleTowerRecordsApp *app);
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

void ov74_021D7784(void *data);

BOOL CheckIfAOrBPressed(BattleTowerRecordsApp *app);

inline u8 ProcessUpButton(BattleTowerRecordsApp *app);

inline u8 ProcessDownButton(BattleTowerRecordsApp *app);

BOOL ov74_021D77C4(BattleTowerRecordsApp *app);

BOOL ov74_021D78BC(BattleTowerRecordsApp *app);

BOOL ov74_021D78EC(BattleTowerRecordsApp *app);
void InitBackgrounds(BattleTowerRecordsApp *app);

void FreeBackgrounds(BattleTowerRecordsApp *app);

void LoadBackgrounds(BattleTowerRecordsApp *app);

void InitWindows(BattleTowerRecordsApp *app);

void FreeWindows(BattleTowerRecordsApp *app);

void InitMessages(BattleTowerRecordsApp *app);

void FreeMessages(BattleTowerRecordsApp *app);

void PrintLabeledWinStreak(BattleTowerRecordsApp *app, Window *window, u8 challengeMode, u8 statIndex, u8 yOffset)
{
    u16 recordStat = GameRecords_GetRecordValue((GameRecords *)app->frontier, statIndex);
    u16 latestStat = GameRecords_GetRecordValue((GameRecords *)app->frontier, statIndex + 1);
    u16 streakIsActive = WifiBattleTowerRecord_UpdateBitFlag(app->towerRecord, 8 + challengeMode, 0);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, app->strMan.resultStrs[streakIsActive], 4, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(3, 4, 0), NULL);
    StringTemplate_SetNumber(app->strMan.strTemplate, 0, latestStat, 4, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_Format(app->strMan.strTemplate, app->strMan.string, app->strMan.resultStrs[4]);

    int xOffset = 168 - Font_CalcStringWidth(FONT_SYSTEM, app->strMan.string, 0) - 4;
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, app->strMan.string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

    yOffset += 24;
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, app->strMan.resultStrs[2], 4, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(3, 4, 0), NULL);
    StringTemplate_SetNumber(app->strMan.strTemplate, 0, recordStat, 4, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_Format(app->strMan.strTemplate, app->strMan.string, app->strMan.resultStrs[4]);

    xOffset = 168 - Font_CalcStringWidth(FONT_SYSTEM, app->strMan.string, 0) - 4;
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, app->strMan.string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_CopyToVRAM(window);
}

void PrintRecordsScreen(BattleTowerRecordsApp *app)
{
    MessageLoader_GetString(app->strMan.msgLoader, 0 + app->resultsType, app->strMan.string);

    int xOffset = 192 - Font_CalcStringWidth(FONT_SYSTEM, app->strMan.string, 0);
    Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RESULTS_HEADER], FONT_SYSTEM, app->strMan.string, xOffset / 2, 8, TEXT_SPEED_INSTANT, TEXT_COLOR(15, 2, 0), NULL);
    MessageLoader_GetString(app->strMan.msgLoader, BattleTowerRecordsApp_Text_SingleRecord + app->resultsType, app->strMan.string);
    Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RESULTS_FIRST_LABEL], FONT_SYSTEM, app->strMan.string, 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(3, 4, 0), NULL);
    MessageLoader_GetString(app->strMan.msgLoader, BattleTowerRecordsApp_Text_DoubleRecord + app->resultsType, app->strMan.string);
    Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RESULTS_FIRST_VALUE], FONT_SYSTEM, app->strMan.string, 0, 3, TEXT_SPEED_INSTANT, TEXT_COLOR(3, 4, 0), NULL);

    switch (app->resultsType) {
    case TOWER_RECORDS_RESULTS_SOLO:
        PrintLabeledWinStreak(app, &app->windows[WINDOW_RESULTS_SECOND_LABEL], BATTLE_TOWER_MODE_SINGLE, RECORD_TOWER_STREAK_SINGLE, 0);
        PrintLabeledWinStreak(app, &app->windows[WINDOW_RESULTS_SECOND_VALUE], BATTLE_TOWER_MODE_DOUBLE, RECORD_TOWER_STREAK_DOUBLE, 3);
        break;
    case TOWER_RECORDS_RESULTS_MULTI:
        PrintLabeledWinStreak(app, &app->windows[WINDOW_RESULTS_SECOND_LABEL], BATTLE_TOWER_MODE_MULTI, RECORD_TOWER_STREAK_MULTI, 0);
        PrintLabeledWinStreak(app, &app->windows[WINDOW_RESULTS_SECOND_VALUE], BATTLE_TOWER_MODE_LINK_MULTI, RECORD_TOWER_STREAK_LINK_MULTI, 3);
        break;
    case TOWER_RECORDS_RESULTS_WIFI:
        MessageLoader_GetString(app->strMan.msgLoader, BattleTowerRecordsApp_Text_Rank, app->strMan.string);
        Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RESULTS_SECOND_LABEL], FONT_SYSTEM, app->strMan.string, 4, 10, TEXT_SPEED_INSTANT, TEXT_COLOR(3, 4, 0), NULL);
        StringTemplate_SetNumber(app->strMan.strTemplate, 0, WifiBattleTowerRecord_UpdateRank(app->towerRecord, 0), 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(app->strMan.strTemplate, app->strMan.string, app->strMan.resultStrs[5]);

        xOffset = 64 - Font_CalcStringWidth(FONT_SYSTEM, app->strMan.string, 0);
        xOffset = xOffset / 2 + 64;

        Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RESULTS_SECOND_LABEL], FONT_SYSTEM, app->strMan.string, xOffset, 10, TEXT_SPEED_INSTANT, TEXT_COLOR(5, 6, 0), NULL);
        PrintLabeledWinStreak(app, &app->windows[WINDOW_RESULTS_SECOND_VALUE], BATTLE_TOWER_MODE_WIFI, RECORD_TOWER_STREAK_WIFI, 3);
        break;
    }
}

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

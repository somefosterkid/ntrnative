#include "pch/global_pch.h"
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetCountryName BufferCountryName
#define StringTemplate_SetRegionName BufferCityName
#define Text_AddPrinterWithParamsAndColor AddTextPrinterParameterized2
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

void PrintLabeledWinStreak(BattleTowerRecordsApp *app, Window *window, u8 challengeMode, u8 statIndex, u8 yOffset);

void PrintRecordsScreen(BattleTowerRecordsApp *app);

void LoadWifiTrainersInfo(BattleTowerRecordsApp *app);

void FreeWifiTrainerNames(BattleTowerRecordsApp *app);

void PrintWifiTrainersList(BattleTowerRecordsWifiTrainer *app, Window *window, String *cancelStr, u8 topRow, u8 unused, u8 unused2);

void PrintRankingScreen(BattleTowerRecordsApp *app);

void PrintSelectedWifiTrainersHomeCountry(BattleTowerRecordsApp *app)
{
    BattleTowerRecordsWifiTrainer *trainer = &app->wifiTrainers[app->selectedRow * TRAINERS_PER_ROW + app->selectedCol];

    if (trainer->country == 0) {
        Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RANKINGS_MESSAGE], FONT_SYSTEM, app->strMan.noCountryStr, 0, 4, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
    } else if (trainer->region == 0) {
        StringTemplate_SetCountryName(app->strMan.strTemplate, 0, trainer->country);
        StringTemplate_Format(app->strMan.strTemplate, app->strMan.string, app->strMan.countryStr);
        Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RANKINGS_MESSAGE], FONT_SYSTEM, app->strMan.string, 0, 4, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
    } else {
        StringTemplate_SetCountryName(app->strMan.strTemplate, 0, trainer->country);
        StringTemplate_SetRegionName(app->strMan.strTemplate, 1, trainer->country, trainer->region);
        StringTemplate_Format(app->strMan.strTemplate, app->strMan.string, app->strMan.countryAndCityStr);
        Text_AddPrinterWithParamsAndColor(&app->windows[WINDOW_RANKINGS_MESSAGE], FONT_SYSTEM, app->strMan.string, 0, 4, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
    }

    Window_CopyToVRAM(&app->windows[WINDOW_RANKINGS_MESSAGE]);
    UpdateSpriteAnimations(app, FALSE);
}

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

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

static BOOL LoadAssets(BattleTowerRecordsApp *app);
static BOOL FreeAssets(BattleTowerRecordsApp *app);
static void SetGXBanks(void);
static void VBlankCallback(void *data);
static BOOL CheckIfAOrBPressed(BattleTowerRecordsApp *app);
static BOOL ProcessRankScreenInput(BattleTowerRecordsApp *app);
static void InitBackgrounds(BattleTowerRecordsApp *app);
static void FreeBackgrounds(BattleTowerRecordsApp *app);
static void LoadBackgrounds(BattleTowerRecordsApp *app);
static void InitWindows(BattleTowerRecordsApp *app);
static void FreeWindows(BattleTowerRecordsApp *app);
static void InitMessages(BattleTowerRecordsApp *app);
static void FreeMessages(BattleTowerRecordsApp *app);
static void PrintRecordsScreen(BattleTowerRecordsApp *app);
static void LoadWifiTrainersInfo(BattleTowerRecordsApp *app);
static void FreeWifiTrainerNames(BattleTowerRecordsApp *app);
static void PrintRankingScreen(BattleTowerRecordsApp *app);
static void PrintWifiTrainersList(BattleTowerRecordsWifiTrainer *app, Window *window, String *cancelStr, u8 topRow, u8 unused, u8 unused2);
static void PrintSelectedWifiTrainersHomeCountry(BattleTowerRecordsApp *app);
static void PrintSelectedWifiTrainersMessage(BattleTowerRecordsApp *app);
static void ClearMessageText(BattleTowerRecordsApp *app);
static void InitSpriteSystem(BattleTowerRecordsApp *app);
static void FreeSpriteSystem(BattleTowerRecordsApp *app);
static void DrawSprites(BattleTowerRecordsApp *app);
static void TransferSpriteSystemOam(void);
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

void LoadSprites(BattleTowerRecordsApp *app)
{

    for (int i = 0; i < SNELEMS(app->sprites); i++) {
        app->sprites[i] = SpriteSystem_NewSpriteFromResourceHeader(app->spriteSys, app->spriteMan, &sSpriteTemplates[i]);
    }

    Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_UP], FALSE);
    Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_UNK], FALSE);
    Sprite_SetAnimateFlag(app->sprites[SPRITE_TEMPLATE_CURSOR], TRUE);
    Sprite_SetAnimateFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_UP], TRUE);
    Sprite_SetAnimateFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_DOWN], TRUE);
    Sprite_SetExplicitPriority(app->sprites[SPRITE_TEMPLATE_UNK], 3);
}

void DeleteSprites(BattleTowerRecordsApp *app)
{
    for (int i = 0; i < SNELEMS(app->sprites); i++) {
        Sprite_Delete2(app->sprites[i]);
    }
}

void UpdateSpriteAnimations(BattleTowerRecordsApp *app, BOOL cancelSelected)
{
    BOOL animate;
    if (cancelSelected == FALSE) {
        Sprite_SetExplicitPalette(app->sprites[SPRITE_TEMPLATE_CURSOR], 1);
        animate = FALSE;
    } else {
        Sprite_SetExplicitPalette(app->sprites[SPRITE_TEMPLATE_CURSOR], 0);
        animate = TRUE;
    }

    Sprite_SetAnimateFlag(app->sprites[SPRITE_TEMPLATE_CURSOR], animate);
    Sprite_SetAnimateFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_UP], animate);
    Sprite_SetAnimateFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_DOWN], animate);
}

void UpdateSpritePositions(BattleTowerRecordsApp *app, u8 selectedRow, u8 cursorCol, u8 cursorRow)
{
    if (app->topRowIndex == 10 - 2) {
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_UNK], TRUE);

        if (selectedRow == 10) {
            Sprite_SetAnimFrame(app->sprites[SPRITE_TEMPLATE_UNK], 1);
            Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_CURSOR], FALSE);
        } else {
            Sprite_SetAnimFrame(app->sprites[SPRITE_TEMPLATE_UNK], 0);
            Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_CURSOR], TRUE);
        }
    } else {
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_CURSOR], TRUE);
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_UNK], FALSE);
    }

    switch (app->topRowIndex) {
    case 0:
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_UP], FALSE);
        break;
    case RANKING_SCREEN_ROWS - 2:
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_DOWN], FALSE);
        break;
    default:
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_UP], TRUE);
        Sprite_SetDrawFlag(app->sprites[SPRITE_TEMPLATE_SCROLL_DOWN], TRUE);
        break;
    }

    Sprite_SetPositionXY(app->sprites[SPRITE_TEMPLATE_CURSOR], cursorCol * 72 + 54, cursorRow * 24 + 68);
}

#include "global.h"

#include "constants/heap.h"

#include "bag_cursor.h"
#include "bag_types_def.h"
#include "bg_window.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "overlay_12_field_battle_dto.h"
#include "overlay_80_frontier_opponent.h"
#include "mail_message_types.h"
#include "sav_chatot.h"
#include "player_data.h"
#include "save_palpad.h"
#include "save_frontier.h"
#include "constants/battle.h"
#include "overlay_80_battle_hall.h"
#include "frontier/frontier_script_manager.h"
#include "frontier/frontier_menu_manager.h"
#include "pokedex.h"
#include "game_stats.h"

struct BattleFrontier;
struct BattleHallSave;
struct CaptureAttempt;
struct SOUND_CHATOT;
struct FrontierMenuManager;
struct FrontierScriptContext;
struct FrontierScriptManager;
struct GameStats;
struct JournalEntry;
struct Menu;
struct MsgData;
struct PCBoxes;
struct SavePalPad;
struct Party;
struct Pokedex;
struct Pokemon;
struct Poketch;
struct MessageFormat;
struct PlayerProfile;
struct WiFiHistory;
typedef struct BattleFrontier BattleFrontier;
typedef u16 charcode_t;
typedef struct Menu Menu;
typedef struct PCBoxes PCBoxes;
enum BattleBackground {
    BACKGROUND_PLAIN = 0,
    BACKGROUND_WATER,
    BACKGROUND_CITY,
    BACKGROUND_FOREST,
    BACKGROUND_MOUNTAIN,
    BACKGROUND_SNOW,
    BACKGROUND_INDOORS_1,
    BACKGROUND_INDOORS_2,
    BACKGROUND_INDOORS_3,
    BACKGROUND_CAVE_1,
    BACKGROUND_CAVE_2,
    BACKGROUND_CAVE_3,
    BACKGROUND_AARON,
    BACKGROUND_BERTHA,
    BACKGROUND_FLINT,
    BACKGROUND_LUCIAN,
    BACKGROUND_CYNTHIA,
    BACKGROUND_DISTORTION_WORLD,
    BACKGROUND_BATTLE_TOWER,
    BACKGROUND_BATTLE_FACTORY,
    BACKGROUND_BATTLE_ARCADE,
    BACKGROUND_BATTLE_CASTLE,
    BACKGROUND_BATTLE_HALL,
};
typedef struct WiFiHistory WiFiHistory;
typedef struct JournalEntry JournalEntry;
typedef struct Poketch Poketch;
enum TimeOfDay {
    TIMEOFDAY_MORNING = 0,
    TIMEOFDAY_DAY = 1,
    TIMEOFDAY_TWILIGHT = 2,
    TIMEOFDAY_NIGHT = 3,
    TIMEOFDAY_LATE_NIGHT = 4,
};
typedef struct BattleRecords {
    int totalTurns;
    int totalFainted;
    int totalDamage;
} BattleRecords;
typedef struct CaptureAttempt CaptureAttempt;
void BattleSetup_Delete(FieldBattleDTO *dto);
BOOL IsBattleResultWin(u32 battleResult);
void *Frontier_GetData(BattleFrontier *frontier);

BOOL FrtCmd_143(FrontierScriptContext *ctx);

BOOL FrtCmd_143(FrontierScriptContext *ctx) {
    BattleHall *battleHall = Frontier_GetData(ctx->frontierSystem->frontier);
    FieldBattleDTO *dto = battleHall->dto;

    battleHall->wonBattle = IsBattleResultWin(dto->resultMask);
    BattleSetup_Delete(dto);

    return 0;
}

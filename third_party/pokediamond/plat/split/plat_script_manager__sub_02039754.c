#include "script_manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/approach_type.h"
#include "constants/battle.h"
#include "constants/fieldmap.h"
#include "generated/bg_event_types.h"

#include "data/field/hidden_items.h"
#include "field/field_system.h"

#include "field_script_context.h"
#include "field_task.h"
#include "heap.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_object.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "player_avatar.h"
#include "start_menu.h"
#include "string_gf.h"
#include "trainer_data.h"
#include "vars_flags.h"

#include "res/field/maps/scr_seq.naix"

// clang-format off
#define SCRIPT_RANGE_TABLE(Entry) \
    Entry(SCRIPT_ID_OFFSET_SCRATCH_OFF_CARDS,              scripts_scratch_off_cards,              TEXT_BANK_SCRATCH_OFF_CARDS) \
    Entry(SCRIPT_ID_OFFSET_BATTLE_FRONTIER_RECORDS,        scripts_battle_frontier_records,        TEXT_BANK_BATTLE_FRONTIER_RECORDS) \
    Entry(SCRIPT_ID_OFFSET_POKEMON_CENTER_DAILY_TRAINERS,  scripts_pokemon_center_daily_trainers,  TEXT_BANK_POKEMON_CENTER_DAILY_TRAINERS) \
    Entry(SCRIPT_ID_OFFSET_COUNTERPART_TALK,               scripts_counterpart_talk,               TEXT_BANK_COUNTERPART_TALK) \
    Entry(SCRIPT_ID_OFFSET_MYSTERY_GIFT_DELIVERYMAN,       scripts_mystery_gift_deliveryman,       TEXT_BANK_MYSTERY_GIFT_DELIVERYMAN) \
    Entry(SCRIPT_ID_OFFSET_TV_REPORTER_INTERVIEWS,         scripts_tv_reporter_interviews,         TEXT_BANK_TV_REPORTER_INTERVIEWS) \
    Entry(SCRIPT_ID_OFFSET_TV_BROADCAST,                   scripts_tv_broadcast,                   TEXT_BANK_TV_PROGRAMS) \
    Entry(SCRIPT_ID_OFFSET_FIELD_MOVES,                    scripts_field_moves,                    TEXT_BANK_FIELD_MOVES) \
    Entry(SCRIPT_ID_OFFSET_POKEDEX_RATINGS,                scripts_pokedex_ratings,                TEXT_BANK_POKEDEX_RATINGS) \
    Entry(SCRIPT_ID_OFFSET_UNUSED_0397,                    scripts_unused_0397,                    TEXT_BANK_COMMON_STRINGS) \
    Entry(SCRIPT_ID_OFFSET_CONTESTS,                       scripts_contests,                       TEXT_BANK_CONTEST_COMMON) \
    Entry(SCRIPT_ID_OFFSET_FOLLOWER_PARTNERS,              scripts_follower_partners,              TEXT_BANK_FOLLOWER_PARTNERS) \
    Entry(SCRIPT_ID_OFFSET_INIT_NEW_GAME,                  scripts_init_new_game,                  TEXT_BANK_COMMON_STRINGS) \
    Entry(SCRIPT_ID_OFFSET_DAY_CARE_COMMON,                scripts_day_care_common,                TEXT_BANK_DAY_CARE_COMMON) \
    Entry(SCRIPT_ID_OFFSET_POFFIN_COMMON,                  scripts_poffin_common,                  TEXT_BANK_POFFIN_COMMON) \
    Entry(SCRIPT_ID_OFFSET_GROUP_CONNECTION,               scripts_group_connection,               TEXT_BANK_GROUP_CONNECTION) \
    Entry(SCRIPT_ID_OFFSET_POKEMON_CENTER_B1F_COMMON,      scripts_pokemon_center_b1f_common,      TEXT_BANK_POKEMON_CENTER_B1F_COMMON) \
    Entry(SCRIPT_ID_OFFSET_COMMUNICATION_CLUB,             scripts_communication_club,             TEXT_BANK_COMMUNICATION_CLUB) \
    Entry(SCRIPT_ID_OFFSET_POKEMON_CENTER_2F_COMMON,       scripts_pokemon_center_2f_common,       TEXT_BANK_POKEMON_CENTER_2F_COMMON) \
    Entry(SCRIPT_ID_OFFSET_POKE_RADAR,                     scripts_poke_radar,                     TEXT_BANK_BAG) \
    Entry(SCRIPT_ID_OFFSET_VS_SEEKER,                      scripts_vs_seeker,                      TEXT_BANK_VS_SEEKER) \
    Entry(SCRIPT_ID_OFFSET_RECORD_CHATOT_CRY,              scripts_record_chatot_cry,              TEXT_BANK_RECORD_CHATOT_CRY) \
    Entry(SCRIPT_ID_OFFSET_SAFARI_GAME,                    scripts_safari_game,                    TEXT_BANK_SAFARI_GAME) \
    Entry(SCRIPT_ID_OFFSET_HIDDEN_ITEMS,                   scripts_hidden_items,                   TEXT_BANK_HIDDEN_ITEMS) \
    Entry(SCRIPT_ID_OFFSET_VISIBLE_ITEMS,                  scripts_visible_items,                  TEXT_BANK_VISIBLE_ITEMS) \
    Entry(SCRIPT_ID_OFFSET_DOUBLE_BATTLES,                 scripts_battles,                        TEXT_BANK_COMMON_STRINGS) \
    Entry(SCRIPT_ID_OFFSET_SINGLE_BATTLES,                 scripts_battles,                        TEXT_BANK_COMMON_STRINGS) \
    Entry(SCRIPT_ID_OFFSET_BERRY_TREE_INTERACTIONS,        scripts_berry_tree_interaction,         TEXT_BANK_BERRY_TREES) \
    Entry(SCRIPT_ID_OFFSET_BG_EVENTS,                      scripts_bg_events,                      TEXT_BANK_BG_EVENTS) \
    Entry(SCRIPT_ID_OFFSET_COMMON_SCRIPTS,                 scripts_common,                         TEXT_BANK_COMMON_STRINGS)
// clang-format on

static BOOL FieldTask_RunScript(FieldTask *taskManager);
static ScriptManager *ScriptManager_New();
static void ScriptContext_Free(ScriptContext *ctx);
static void ScriptManager_Init(FieldSystem *fieldSystem, ScriptManager *scriptManager, u16 scriptID, MapObject *object, void *saveType);
static void ScriptContext_LoadAndStart(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID, u8 dummy);
static u16 ScriptContext_LoadAndOffsetID(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID);
static void ScriptContext_Load(FieldSystem *fieldSystem, ScriptContext *ctx, int scriptFile, u32 textBank);
static void ScriptContext_LoadFromCurrentMap(FieldSystem *fieldSystem, ScriptContext *ctx);
static void ScriptContext_JumpToOffsetID(ScriptContext *ctx, u16 param1);
static void *ScriptContext_LoadScripts(int headerID);
static u32 MapHeaderToMsgArchive(int headerID);
BOOL ScriptManager_SetHiddenItem(ScriptManager *scriptManager, u16 scriptID);
static u16 FieldSystem_GetFixedInitScriptID(const u8 *initScriptBytes, u8 initScriptType);
static u16 FieldSystem_GetFrameTableInitScriptID(FieldSystem *fieldSystem, const u8 *initScriptBytes, u8 initScriptType);

void ScriptManager_Set(FieldSystem *fieldSystem, u16 scriptID, MapObject *object);

void ScriptManager_SetApproachingTrainer(FieldSystem *fieldSystem, MapObject *object, int sightRange, int direction, int scriptID, int trainerID, enum ApproachType approachType, int approachNum);

void ScriptManager_Start(FieldTask *taskManager, u16 scriptID, MapObject *object, void *saveType);

void ScriptManager_Change(FieldTask *taskManager, u16 scriptID, MapObject *object);

BOOL FieldTask_RunScript(FieldTask *taskManager);

ScriptManager *ScriptManager_New();

void ScriptContext_Free(ScriptContext *ctx);

void ScriptManager_Init(FieldSystem *fieldSystem, ScriptManager *scriptManager, u16 scriptID, MapObject *object, void *saveType);

ScriptContext *ScriptContext_CreateAndStart(FieldSystem *fieldSystem, u16 scriptID);

void ScriptContext_LoadAndStart(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID, u8 dummy);

u16 ScriptContext_LoadAndOffsetID(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID);

void ScriptContext_Load(FieldSystem *fieldSystem, ScriptContext *ctx, int scriptFile, u32 textBank);

void ScriptContext_LoadFromCurrentMap(FieldSystem *fieldSystem, ScriptContext *ctx);

void *ScriptManager_GetMemberPtr(ScriptManager *scriptManager, u32 member);

void *FieldSystem_GetScriptMemberPtr(FieldSystem *fieldSystem, u32 member);

void FieldSystem_ShowStartMenu(FieldSystem *fieldSystem);

void ScriptContext_JumpToOffsetID(ScriptContext *ctx, u16 offsetID);

void *ScriptContext_LoadScripts(int headerID);

u32 MapHeaderToMsgArchive(int headerID);

u16 *FieldSystem_GetVarPointer(FieldSystem *fieldSystem, u16 varID);

u16 FieldSystem_TryGetVar(FieldSystem *fieldSystem, u16 varID);

u16 FieldSystem_GetGraphicsID(FieldSystem *fieldSystem, u16 graphicsVarID);

BOOL FieldSystem_CheckFlag(FieldSystem *fieldSystem, u16 flagID);

void FieldSystem_SetFlag(FieldSystem *fieldSystem, u16 flagID);

void FieldSystem_ClearFlag(FieldSystem *fieldSystem, u16 flagID);

void FieldSystem_ClearLocalFlags(FieldSystem *fieldSystem);

void FieldSystem_ClearDailyFlags(FieldSystem *fieldSystem);

void FieldSystem_SetScriptParameters(FieldSystem *fieldSystem, u16 scriptParam0, u16 scriptParam1, u16 scriptParam2, u16 scriptParam3);

u16 Script_GetTrainerID(u16 scriptID);

int Script_GetTrainerBattlerIndex(u16 scriptID);

BOOL Script_IsTrainerDoubleBattle(u16 trainerID);

BOOL Script_IsTrainerDefeated(FieldSystem *fieldSystem, u16 trainerID);

void Script_SetTrainerDefeated(FieldSystem *fieldSystem, u16 trainerID);

void Script_ClearTrainerDefeated(FieldSystem *fieldSystem, u16 trainerID);

u16 Script_GetHiddenItemFlag(u16 scriptID);

u16 Script_GetHiddenItemScript(u16 scriptID);

extern u16 sIronIslandHiddenItemFlags[4][2];

extern u16 sFloaromaMeadowHiddenItemFlags[6];

void FieldSystem_ClearDailyHiddenItemFlags(FieldSystem *fieldSystem);

u8 Script_GetHiddenItemRange(u16 scriptID);

BOOL ScriptManager_SetHiddenItem(ScriptManager *scriptManager, u16 scriptID);

HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems(FieldSystem *fieldSystem, enum HeapID heapID)
{
    HiddenItemTilePosition *hiddenItems;
    const BgEvent *bgEvents;
    int playerX, playerZ, eventIndex, numBgEvents, itemIndex, distance;
    int playerMinX, playerMaxX, playerMinZ, playerMaxZ;

    itemIndex = 0;
    numBgEvents = sub_02034AF8(fieldSystem);
    numBgEvents++;
    hiddenItems = Heap_Alloc(heapID, sizeof(HiddenItemTilePosition) * numBgEvents);

    if (numBgEvents == 1) {
        hiddenItems[0].range = 0xff;
        hiddenItems[0].screenTileX = 0xffff;
        hiddenItems[0].screenTileZ = 0xffff;
        return hiddenItems;
    }

    bgEvents = MapHeaderData_GetBgEvents(fieldSystem);

    if (bgEvents == NULL) {
        hiddenItems[0].range = 0xff;
        hiddenItems[0].screenTileX = 0xffff;
        hiddenItems[0].screenTileZ = 0xffff;
        return hiddenItems;
    }

    playerX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
    playerZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
    playerMinX = playerX - 7;
    playerMaxX = playerX + 7;
    playerMinZ = playerZ - 7;
    playerMaxZ = playerZ + 6;

    if (playerMinX < 0) {
        playerMinX = 0;
    }

    if (playerMinZ < 0) {
        playerMinZ = 0;
    }

    for (eventIndex = 0; eventIndex < numBgEvents; eventIndex++) {
        if ((bgEvents[eventIndex].type == BG_EVENT_TYPE_HIDDEN_ITEM) && (FieldSystem_CheckFlag(fieldSystem, Script_GetHiddenItemFlag(bgEvents[eventIndex].script)) == FALSE)) {
            if ((bgEvents[eventIndex].x >= playerMinX) && (bgEvents[eventIndex].x <= playerMaxX) && (bgEvents[eventIndex].z >= playerMinZ) && (bgEvents[eventIndex].z <= playerMaxZ)) {
                hiddenItems[itemIndex].range = Script_GetHiddenItemRange(bgEvents[eventIndex].script);
                distance = (playerX - bgEvents[eventIndex].x);
                hiddenItems[itemIndex].screenTileX = abs(7 - distance);
                distance = (playerZ - bgEvents[eventIndex].z);
                hiddenItems[itemIndex].screenTileZ = abs(7 - distance);
                itemIndex++;
            }
        }
    }

    hiddenItems[itemIndex].range = 0xff;
    hiddenItems[itemIndex].screenTileX = 0xffff;
    hiddenItems[itemIndex].screenTileZ = 0xffff;

    return hiddenItems;
}

void FieldSystem_InitNewGameState(FieldSystem *fieldSystem);

void FieldSystem_RunScript(FieldSystem *fieldSystem, u16 scriptID);

BOOL FieldSystem_RunInitScript(FieldSystem *fieldSystem, u8 initScriptType);

#define GET8(bytes)  *bytes
#define GET16(bytes) bytes[0] + (bytes[1] << 8)
#define GET32(bytes) bytes[0] + (bytes[1] << 8) + (bytes[2] << 16) + (bytes[3] << 24)

u16 FieldSystem_GetFixedInitScriptID(const u8 *initScriptBytes, u8 initScriptType);

u16 FieldSystem_GetFrameTableInitScriptID(FieldSystem *fieldSystem, const u8 *initScriptBytes, u8 initScriptType);

#include "pch/global_pch.h"
#include "script_manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/approach_type.h"
#include "constants/battle.h"
#include "constants/fieldmap.h"
#include "generated/bg_event_types.h"

#ifndef POKEPLATINUM_DATA_FIELD_HIDDEN_ITEMS_H
#define POKEPLATINUM_DATA_FIELD_HIDDEN_ITEMS_H

#include "constants/items.h"
#include "generated/vars_flags.h"

#include "../../layer/hidden_item.h"

#define HIDDEN_ITEM_ENTRY(item_in, qty_in, range_in, script_in)                                                    \
    {                                                                                                              \
        .item = item_in, .qty = qty_in, .range = range_in, .pad = 0, .script = script_in - HIDDEN_ITEM_FLAGS_START \
    }

// clang-format off
extern const HiddenItem gHiddenItems[257];
// clang-format on

#endif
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

BOOL FieldTask_RunScript(FieldTask *taskManager);
ScriptManager *ScriptManager_New();
void ScriptContext_Free(ScriptContext *ctx);
void ScriptManager_Init(FieldSystem *fieldSystem, ScriptManager *scriptManager, u16 scriptID, MapObject *object, void *saveType);
void ScriptContext_LoadAndStart(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID, u8 dummy);
u16 ScriptContext_LoadAndOffsetID(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID);
void ScriptContext_Load(FieldSystem *fieldSystem, ScriptContext *ctx, int scriptFile, u32 textBank);
void ScriptContext_LoadFromCurrentMap(FieldSystem *fieldSystem, ScriptContext *ctx);
void ScriptContext_JumpToOffsetID(ScriptContext *ctx, u16 param1);
void *ScriptContext_LoadScripts(int headerID);
u32 MapHeaderToMsgArchive(int headerID);
static BOOL ScriptManager_SetHiddenItem(ScriptManager *scriptManager, u16 scriptID);
static u16 FieldSystem_GetFixedInitScriptID(const u8 *initScriptBytes, u8 initScriptType);
u16 FieldSystem_GetFrameTableInitScriptID(FieldSystem *fieldSystem, const u8 *initScriptBytes, u8 initScriptType);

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

/* D/P script ranges (threshold, scr_seq file, msg bank); Platinum generates this from SCRIPT_RANGE_TABLE */
#define DP_SCRIPT_RANGE_TABLE(X) \
    X(10300, 977, 496) \
    X(10200, 373, 332) \
    X(10150, 1042, 562) \
    X(10100, 1041, 563) \
    X(10000, 375, 334) \
    X(9950, 376, 335) \
    X(9900, 365, 199) \
    X(9800, 206, 203) \
    X(9700, 387, 378) \
    X(9600, 377, 199) \
    X(9500, 464, 492) \
    X(9400, 391, 381) \
    X(9300, 372, 329) \
    X(9200, 388, 379) \
    X(9100, 0, 9) \
    X(9000, 207, 207) \
    X(8970, 390, 7) \
    X(8950, 463, 486) \
    X(8900, 389, 380) \
    X(8800, 462, 485) \
    X(8000, 374, 333) \
    X(7000, 370, 325) \
    X(5000, 1040, 199) \
    X(3000, 1040, 199) \
    X(2800, 378, 350) \
    X(2500, 1, 13) \
    X(2000, 205, 199)

u16 ScriptContext_LoadAndOffsetID(FieldSystem *fieldSystem, ScriptContext *ctx, u16 scriptID)
{
    u16 retScriptID = scriptID;

#define SCRIPT_ENTRY(threshold, script, textbank) \
    else if (retScriptID >= threshold) { \
        ScriptContext_Load(fieldSystem, ctx, script, textbank); \
        retScriptID -= threshold; \
    }
    if (0) {}
    DP_SCRIPT_RANGE_TABLE(SCRIPT_ENTRY)
#undef SCRIPT_ENTRY

    else if (retScriptID >= 1) {
        ScriptContext_LoadFromCurrentMap(fieldSystem, ctx);
        retScriptID -= 1;
    } else {
        ScriptContext_Load(fieldSystem, ctx, 369, 317);
        retScriptID = 0;
    }

    return retScriptID;
}

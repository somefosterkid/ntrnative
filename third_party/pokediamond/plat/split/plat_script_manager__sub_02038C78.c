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

void ScriptManager_Set(FieldSystem *fieldSystem, u16 scriptID, MapObject *object)
{
    ScriptManager *scriptManager = ScriptManager_New();

    ScriptManager_Init(fieldSystem, scriptManager, scriptID, object, NULL);
    FieldSystem_CreateTask(fieldSystem, FieldTask_RunScript, scriptManager);
}

void ScriptManager_SetApproachingTrainer(FieldSystem *fieldSystem, MapObject *object, int sightRange, int direction, int scriptID, int trainerID, enum ApproachType approachType, int approachNum)
{
    ScriptManager *scriptManager = FieldTask_GetEnv(fieldSystem->task);
    ApproachingTrainer *trainer = &scriptManager->trainers[approachNum];

    trainer->sightRange = sightRange;
    trainer->direction = direction;
    trainer->scriptID = scriptID;
    trainer->trainerID = trainerID;
    trainer->approachType = approachType;
    trainer->object = object;
}

void ScriptManager_Start(FieldTask *taskManager, u16 scriptID, MapObject *object, void *saveType)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskManager);
    ScriptManager *scriptManager = ScriptManager_New();

    ScriptManager_Init(fieldSystem, scriptManager, scriptID, object, saveType);
    FieldTask_InitCall(taskManager, FieldTask_RunScript, scriptManager);
}

void ScriptManager_Change(FieldTask *taskManager, u16 scriptID, MapObject *object)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskManager);
    ScriptManager *scriptManager = ScriptManager_New();

    ScriptManager_Init(fieldSystem, scriptManager, scriptID, object, NULL);
    FieldTask_InitJump(taskManager, FieldTask_RunScript, scriptManager);
}

BOOL FieldTask_RunScript(FieldTask *taskManager)
{
    int i;
    FieldSysFunc scriptFunction;
    ScriptContext *ctx = NULL;
    ScriptManager *scriptManager = FieldTask_GetEnv(taskManager);
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskManager);

    switch (scriptManager->state) {
    case 0:
        scriptManager->ctx[SCRIPT_CONTEXT_MAIN] = ScriptContext_CreateAndStart(fieldSystem, scriptManager->scriptID);
        scriptManager->numActiveContexts = 1;
        scriptManager->strTemplate = StringTemplate_New(8, 64, HEAP_ID_FIELD2);
        scriptManager->msgBuf = String_Init(1024, HEAP_ID_FIELD2);
        scriptManager->tmpBuf = String_Init(1024, HEAP_ID_FIELD2);
        scriptManager->state++;
    case 1:
        for (i = 0; i < NUM_SCRIPT_CONTEXTS; i++) {
            ctx = scriptManager->ctx[i];

            if (ctx != NULL && ScriptContext_Run(ctx) == FALSE) {
                ScriptContext_Free(ctx);

                GF_ASSERT(scriptManager->numActiveContexts != 0);

                scriptManager->ctx[i] = NULL;
                scriptManager->numActiveContexts--;
            }
        }

        if (scriptManager->numActiveContexts <= 0) {
            scriptFunction = scriptManager->function;
            StringTemplate_Free(scriptManager->strTemplate);
            String_Free(scriptManager->msgBuf);
            String_Free(scriptManager->tmpBuf);
            scriptManager->magic = 0;
            Heap_Free(scriptManager);

            if (scriptFunction != NULL) {
                scriptFunction(fieldSystem);
                return FALSE;
            }

            return TRUE;
        }
        break;
    }

    return FALSE;
}

ScriptManager *ScriptManager_New()
{
    ScriptManager *scriptManager = Heap_Alloc(HEAP_ID_FIELD2, sizeof(ScriptManager));

    GF_ASSERT(scriptManager != NULL);

    memset(scriptManager, 0, sizeof(ScriptManager));
    scriptManager->magic = SCRIPT_MANAGER_MAGIC_NUMBER;
    return scriptManager;
}

void ScriptContext_Free(ScriptContext *ctx)
{
    MessageLoader_Free(ctx->loader);
    Heap_Free(ctx->scripts);
    Heap_Free(ctx);
}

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

HiddenItemTilePosition *FieldSystem_GetNearbyHiddenItems(FieldSystem *fieldSystem, enum HeapID heapID);

void FieldSystem_InitNewGameState(FieldSystem *fieldSystem);

void FieldSystem_RunScript(FieldSystem *fieldSystem, u16 scriptID);

BOOL FieldSystem_RunInitScript(FieldSystem *fieldSystem, u8 initScriptType);

#define GET8(bytes)  *bytes
#define GET16(bytes) bytes[0] + (bytes[1] << 8)
#define GET32(bytes) bytes[0] + (bytes[1] << 8) + (bytes[2] << 16) + (bytes[3] << 24)

u16 FieldSystem_GetFixedInitScriptID(const u8 *initScriptBytes, u8 initScriptType);

u16 FieldSystem_GetFrameTableInitScriptID(FieldSystem *fieldSystem, const u8 *initScriptBytes, u8 initScriptType);

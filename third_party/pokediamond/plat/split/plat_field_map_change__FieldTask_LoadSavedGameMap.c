#include "pch/global_pch.h"
#define FieldOverworldState_GetSpecialLocation LocalFieldData_GetDynamicWarp
#define FieldSystem_IsRunningApplication FieldSystem_ApplicationIsRunning
#define FieldSystem_StartBugContestTimer sub_0204B0F8
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define FieldTask_GetState TaskManager_GetStatePtr
#define SaveData_GetFieldOverworldState Save_LocalFieldData_Get
#define SaveData_GetVarsFlags Save_VarsFlags_Get
#define SystemFlag_CheckCommunicationClubAccessible sub_0205F174
#define SystemFlag_HandleJournalAcquired sub_0205F2D4
#include "field_map_change.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map_load.h"
#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "constants/overworld_weather.h"

#include "struct_defs/map_load_mode.h"
#include "struct_defs/player_data.h"

#include "field/field_system.h"
#include "overlay005/map_name_popup.h"
#include "overlay005/ov5_021E135C.h"
#include "overlay005/save_info_window.h"
#include "overlay005/struct_ov5_021D432C_decl.h"
#include "overlay006/field_warp.h"
#include "overlay006/hm_cut_in.h"
#include "underground/comm_manager.h"
#include "underground/secret_bases.h"
#include "underground/top_screen.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "communication_system.h"
#include "field_bgm.h"
#include "field_map_change_flags.h"
#include "field_message.h"
#include "field_overworld_state.h"
#include "field_overworld_weather.h"
#include "field_system.h"
#include "field_task.h"
#include "field_transition.h"
#include "game_overlay.h"
#include "heap.h"
#include "inlines.h"
#include "journal.h"
#include "location.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "map_object.h"
#include "menu.h"
#include "message.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "pokeradar.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "sound.h"
#include "sound_playback.h"
#include "spawn_locations.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "system.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_attributes.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "underground.h"
#include "underground_map_transition.h"
#include "union_room.h"
#include "unk_0203D1B8.h"
#include "unk_020559DC.h"
#include "unk_0205C22C.h"
#include "vars_flags.h"

#include "res/text/bank/pokemon_center_2f_common.h"

FS_EXTERN_OVERLAY(underground);

typedef struct MapChangeData {
    int state;
    Location nextLocation;
    UnkStruct_ov5_021D432C *unk_18;
} MapChangeData;

typedef struct MapChangeSubData {
    int state;
    Location nextLocation;
} MapChangeSubData;

typedef struct MapChangeFlyData {
    int state;
    SysTask *task;
    Location location;
    UnkStruct_ov5_021D432C *unk_1C;
} MapChangeFlyData;

typedef struct MapChangeFromErrorData {
    BOOL finishedFlag;
    Location location;
} MapChangeFromErrorData;

typedef struct MapChangeFieldWarpData {
    int state;
    enum FieldWarpType fieldWarpType;
    SysTask *task;
    Location location;
} MapChangeFieldWarpData;

typedef struct MapChangeWarpData {
    int state;
    BOOL warpFinished;
    Location nextLocation;
} MapChangeWarpData;

typedef struct MapChangeUnionData {
    int state;
    BOOL unk_04;
    Location location;
} MapChangeUnionData;

enum EnterUndergroundState {
    ENTER_UNDERGROUND_INIT = 0,
    ENTER_UNDERGROUND_INIT_CONFIRM_COMMS_MENU,
    ENTER_UNDERGROUND_CONFIRM_COMMS,
    ENTER_UNDERGROUND_SAVE,
    ENTER_UNDERGROUND_CHECK_SAVE_RESULT,
    ENTER_UNDERGROUND_CANCEL,
    ENTER_UNDERGROUND_FADE_OUT_BGM,
    ENTER_UNDERGROUND_HOLE_ANIM,
    ENTER_UNDERGROUND_FINISH_MAP,
    ENTER_UNDERGROUND_LOAD_UNDERGROUND,
    ENTER_UNDERGROUND_START_MAP,
    ENTER_UNDERGROUND_DESCEND_ANIM,
    ENTER_UNDERGROUND_END,
};

enum ExitUndergroundState {
    EXIT_UNDERGROUND_INIT = 0,
    EXIT_UNDERGROUND_FADE_OUT_BGM,
    EXIT_UNDERGROUND_ASCEND_ANIM,
    EXIT_UNDERGROUND_FINISH_MAP,
    EXIT_UNDERGROUND_LOAD_OVERWORLD,
    EXIT_UNDERGROUND_START_MAP,
    EXIT_UNDERGROUND_HOLE_ANIM,
    EXIT_UNDERGROUND_END,
};

static BOOL FieldTask_ChangeMap(FieldTask *task);
static BOOL FieldTask_LoadNewGameSpawn(FieldTask *task);
static void FieldMapChange_SetNewLocation(FieldSystem *fieldSystem, const Location *param1);
static void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem);
static void FieldMapChange_RemoveTerrainCollisionManager(FieldSystem *fieldSystem);
static void sub_020534BC(FieldSystem *fieldSystem);
static BOOL FieldTask_MapChangeFly(FieldTask *task);
static void FieldTask_FinishFly(FieldTask *task);
static BOOL FieldTransition_FinishMapFly(FieldTask *task);
static void FieldTransition_StartMapAndFadeInFly(FieldTask *task);
static BOOL FieldTransition_StartMapAndFadeInFlySub(FieldTask *task);
static void FieldTask_FadeInFly(FieldTask *task);
static BOOL FieldTask_WaitFadeInFly(FieldTask *task);
static BOOL FieldTask_MapChangeByFieldWarp(FieldTask *task);
static void FieldTask_StartFinishFieldMapFieldWarp(FieldTask *task);
static BOOL FieldTransition_FinishMapFieldWarp(FieldTask *task);
static void FieldTransition_StartMapAndFadeInFieldWarp(FieldTask *task);
static BOOL FieldTransition_StartMapAndFadeInFieldWarpSub(FieldTask *task);
static void FieldTask_FadeInFieldWarp(FieldTask *task);
static BOOL FieldTask_StartUndergroundMapTransition(FieldTask *task, enum UGMapTransition param1);

extern const MapLoadMode sMapLoadMode[5];

extern const WindowTemplate sYesNoWindowTemplate;

void sub_020530C8(FieldSystem *fieldSystem);

void FieldMapChange_SetNewLocation(FieldSystem *fieldSystem, const Location *nextLocation);

void FieldMapChange_Set3DDisplay(FieldSystem *fieldSystem);

void FieldMapChange_UpdateGameData(FieldSystem *fieldSystem, BOOL noWarp);

void FieldMapChange_UpdateGameDataDistortionWorld(FieldSystem *fieldSystem, BOOL param1);

void FieldMapChange_CreateObjects(FieldSystem *fieldSystem);

void FieldMapChange_DeleteObjects(FieldSystem *fieldSystem);

void FieldMapChange_LoadObjects(FieldSystem *fieldSystem);

void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem);

void FieldMapChange_RemoveTerrainCollisionManager(FieldSystem *fieldSystem);

void sub_02053494(FieldSystem *fieldSystem);

void sub_020534BC(FieldSystem *fieldSystem);

void Location_SetToPlayerLocation(Location *location, const FieldSystem *fieldSystem);

BOOL FieldSystem_IsSaveInUnionRoom(const FieldSystem *fieldSystem);

void FieldSystem_SetLocationToUnionRoomExit(FieldSystem *fieldSystem);

BOOL FieldTask_LoadNewGameSpawn(FieldTask *task);

void FieldSystem_SetLoadNewGameSpawnTask(FieldSystem *fieldSystem);

static inline BOOL CheckJournalAcquired(VarsFlags *varsFlags)
{
    return SystemFlag_HandleJournalAcquired(varsFlags, HANDLE_FLAG_CHECK);
}

BOOL FieldTask_LoadSavedGameMap(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    int *state = FieldTask_GetState(task);

    switch (*state) {
    case 0:
        Underground_UpdateGiftPenaltyState(fieldSystem->saveData);

        if (Journal_CheckOpenOnContinue(SaveData_GetJournal(fieldSystem->saveData), CheckJournalAcquired(varsFlags))) {
            sub_02037944(fieldSystem, NULL);
            *state = 4;
            break;
        }
    case 1:
        fieldSystem->journalEntry = Journal_GetSavedPage(SaveData_GetJournal(fieldSystem->saveData), CheckJournalAcquired(varsFlags));

        if (SystemFlag_CheckCommunicationClubAccessible(varsFlags)) {
            FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

            if (FieldSystem_IsSaveInUnionRoom(fieldSystem)) {
                FieldSystem_SetLocationToUnionRoomExit(fieldSystem);
            }

            SystemVars_GetEternaGymFlowerClockState(varsFlags);
            FieldMapChange_SetNewLocation(fieldSystem, FieldOverworldState_GetSpecialLocation(fieldState));
            FieldMapChange_InitTerrainCollisionManager(fieldSystem);
            FieldMapChange_UpdateGameData(fieldSystem, 0);
            FieldMapChange_CreateObjects(fieldSystem);
        } else {
            FieldMapChange_SetNewLocation(fieldSystem, NULL);
            FieldMapChange_InitTerrainCollisionManager(fieldSystem);
            FieldSystem_StartBugContestTimer(fieldSystem);
            FieldMapChange_LoadObjects(fieldSystem);
        }

        sub_02048C58(fieldSystem);
        FieldSystem_RandomizeRoamingPokemonLocations(fieldSystem);
        *state = 2;
        break;
    case 2:
        FieldTransition_StartMapAndFadeIn(task);
        *state = 3;
        break;
    case 3:
        return TRUE;
    case 4:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            *state = 1;
        }
        break;
    }

    return FALSE;
}

void FieldSystem_SetLoadSavedGameMapTask(FieldSystem *fieldSystem);

BOOL FieldTask_LoadMapFromError(FieldTask *task);

void FieldSystem_StartLoadMapFromErrorTask(FieldSystem *fieldSystem);

BOOL FieldTask_ChangeMap(FieldTask *task);

void FieldSystem_StartChangeMapTask(FieldTask *task, const Location *nextLocation);

BOOL FieldTask_ChangeMapSub(FieldTask *task);

void FieldTask_ChangeMapByLocation(FieldTask *task, const Location *nextLocation);

void FieldTask_ChangeMapToLocation(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);

BOOL FieldTask_ChangeMapFull(FieldTask *task);

void FieldTask_StartMapChangeFull(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);

void FieldTask_StartMapChangeFly(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);

void FieldTask_ChangeMapChangeFly(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);

BOOL FieldTask_MapChangeFly(FieldTask *task);

void FieldTask_FinishFly(FieldTask *task);

BOOL FieldTransition_FinishMapFly(FieldTask *task);

void FieldTransition_StartMapAndFadeInFly(FieldTask *task);

BOOL FieldTransition_StartMapAndFadeInFlySub(FieldTask *task);

void FieldTask_FadeInFly(FieldTask *task);

BOOL FieldTask_WaitFadeInFly(FieldTask *task);

void FieldTask_ChangeMapByFieldWarp(FieldTask *task, const Location *location, enum FieldWarpType fieldWarpType);

BOOL FieldTask_MapChangeByFieldWarp(FieldTask *task);

void FieldTask_StartFinishFieldMapFieldWarp(FieldTask *task);

BOOL FieldTransition_FinishMapFieldWarp(FieldTask *task);

void FieldTransition_StartMapAndFadeInFieldWarp(FieldTask *task);

BOOL FieldTransition_StartMapAndFadeInFieldWarpSub(FieldTask *task);

void FieldTask_FadeInFieldWarp(FieldTask *task);

BOOL FieldTask_MapChangeWarp(FieldTask *task);

void FieldSystem_StartMapChangeWarpTask(FieldSystem *fieldSystem, int param1, int param2);

MapChangeUndergroundContext *MapChangeUndergroundContext_New(FieldSystem *fieldSystem);

void FieldTask_SetUndergroundMapChange(FieldSystem *fieldSystem);

BOOL FieldTask_MapChangeToUnderground(FieldTask *task);

BOOL FieldTask_MapChangeFromUnderground(FieldTask *task);

FieldTaskFunc FieldMapChange_GetMapChangeUndergroundTask(const FieldSystem *fieldSystem);

BOOL FieldTask_StartUndergroundMapTransition(FieldTask *task, enum UGMapTransition transition);

BOOL sub_02054494(FieldTask *task);

void sub_020544F0(FieldTask *task, const Location *nextLocation);

BOOL sub_02054538(FieldTask *task);

void sub_020545EC(FieldSystem *fieldSystem);

BOOL sub_02054648(FieldTask *task);

void sub_02054708(FieldTask *task);

BOOL FieldTask_ChangeMapColosseum(FieldTask *task);

void FieldTask_StartChangeMapColosseum(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir);

void sub_02054864(FieldTask *task);

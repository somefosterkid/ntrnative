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

BOOL FieldTask_ChangeMap(FieldTask *task);
BOOL FieldTask_LoadNewGameSpawn(FieldTask *task);
void FieldMapChange_SetNewLocation(FieldSystem *fieldSystem, const Location *param1);
void FieldMapChange_InitTerrainCollisionManager(FieldSystem *fieldSystem);
void FieldMapChange_RemoveTerrainCollisionManager(FieldSystem *fieldSystem);
void sub_020534BC(FieldSystem *fieldSystem);
BOOL FieldTask_MapChangeFly(FieldTask *task);
void FieldTask_FinishFly(FieldTask *task);
BOOL FieldTransition_FinishMapFly(FieldTask *task);
void FieldTransition_StartMapAndFadeInFly(FieldTask *task);
BOOL FieldTransition_StartMapAndFadeInFlySub(FieldTask *task);
void FieldTask_FadeInFly(FieldTask *task);
BOOL FieldTask_WaitFadeInFly(FieldTask *task);
BOOL FieldTask_MapChangeByFieldWarp(FieldTask *task);
void FieldTask_StartFinishFieldMapFieldWarp(FieldTask *task);
BOOL FieldTransition_FinishMapFieldWarp(FieldTask *task);
void FieldTransition_StartMapAndFadeInFieldWarp(FieldTask *task);
BOOL FieldTransition_StartMapAndFadeInFieldWarpSub(FieldTask *task);
void FieldTask_FadeInFieldWarp(FieldTask *task);
BOOL FieldTask_StartUndergroundMapTransition(FieldTask *task, enum UGMapTransition param1);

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

BOOL FieldTask_LoadSavedGameMap(FieldTask *task);

void FieldSystem_SetLoadSavedGameMapTask(FieldSystem *fieldSystem);

BOOL FieldTask_LoadMapFromError(FieldTask *task);

void FieldSystem_StartLoadMapFromErrorTask(FieldSystem *fieldSystem);

BOOL FieldTask_ChangeMap(FieldTask *task);

void FieldSystem_StartChangeMapTask(FieldTask *task, const Location *nextLocation);

BOOL FieldTask_ChangeMapSub(FieldTask *task);

void FieldTask_ChangeMapByLocation(FieldTask *task, const Location *nextLocation)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeSub = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeSubData));

    if (FieldSystem_HasParentProcess(fieldSystem)) {
        GF_ASSERT(FALSE);
        return;
    }

    mapChangeSub->state = 0;
    mapChangeSub->nextLocation = *nextLocation;

    FieldTask_InitCall(task, FieldTask_ChangeMapSub, mapChangeSub);
}

void FieldTask_ChangeMapToLocation(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location location;

    Location_Set(&location, mapHeaderID, warpId, x, z, dir);
    FieldTask_ChangeMapByLocation(task, &location);
}

BOOL FieldTask_ChangeMapFull(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeSubData *mapChangeSub = FieldTask_GetEnv(task);
    Location *nextLocation = &mapChangeSub->nextLocation;

    switch (mapChangeSub->state) {
    case 0:
        FieldBGM_TryFadeIn(fieldSystem, nextLocation->mapHeaderID);
        FieldTransition_FinishMap(task);
        mapChangeSub->state++;
        break;
    case 1:
        FieldTask_ChangeMapByLocation(task, &mapChangeSub->nextLocation);
        mapChangeSub->state++;
        break;
    case 2:
        if (Sound_IsFadeActive()) {
            break;
        }

        FieldBGM_PlayForMapHeader(fieldSystem, nextLocation->mapHeaderID);
        FieldTransition_StartMap(task);
        mapChangeSub->state++;
        break;
    case 3:
        Heap_Free(mapChangeSub);
        return TRUE;
    }

    return FALSE;
}

void FieldTask_StartMapChangeFull(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    MapChangeSubData *mapChangeSub = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeSubData));

    mapChangeSub->state = 0;

    Location_Set(&mapChangeSub->nextLocation, mapHeaderID, warpId, x, z, dir);
    FieldTask_InitCall(task, FieldTask_ChangeMapFull, mapChangeSub);
}

void FieldTask_StartMapChangeFly(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location location;

    Location_Set(&location, mapHeaderID, warpId, x, z, dir);

    MapChangeFlyData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeFlyData));

    mapChangeData->state = 0;
    mapChangeData->task = NULL;
    mapChangeData->location = location;

    FieldSystem_CreateTask(fieldSystem, FieldTask_MapChangeFly, mapChangeData);
}

void FieldTask_ChangeMapChangeFly(FieldTask *task, enum MapHeaderID mapHeaderID, int warpId, int x, int z, int dir)
{
    Location location;

    Location_Set(&location, mapHeaderID, warpId, x, z, dir);

    MapChangeFlyData *mapChangeData = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(MapChangeFlyData));

    mapChangeData->state = 0;
    mapChangeData->task = NULL;
    mapChangeData->location = location;

    FieldTask_InitJump(task, FieldTask_MapChangeFly, mapChangeData);
}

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

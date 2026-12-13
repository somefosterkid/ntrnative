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

BOOL FieldTask_MapChangeToUnderground(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUndergroundContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case ENTER_UNDERGROUND_INIT:
        MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0xcf, HEAP_ID_FIELD2);

        ctx->string = MessageLoader_GetNewString(msgLoader, PokemonCenter2FCommon_Text_CommsWillBeLaunched);
        MessageLoader_Free(msgLoader);

        FieldMessage_AddWindow(fieldSystem->bgConfig, &ctx->window, BG_LAYER_MAIN_3);
        FieldMessage_DrawWindow(&ctx->window, SaveData_GetOptions(fieldSystem->saveData));
        ctx->printerID = FieldMessage_Print(&ctx->window, ctx->string, SaveData_GetOptions(fieldSystem->saveData), TRUE);
        ctx->state = ENTER_UNDERGROUND_INIT_CONFIRM_COMMS_MENU;
        break;
    case ENTER_UNDERGROUND_INIT_CONFIRM_COMMS_MENU:
        if (FieldMessage_FinishedPrinting(ctx->printerID) == TRUE) {
            String_Free(ctx->string);
            LoadStandardWindowGraphics(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BASE_TILE_STANDARD_WINDOW_FRAME, 11, STANDARD_WINDOW_SYSTEM, HEAP_ID_FIELD2);
            ctx->menu = Menu_MakeYesNoChoice(fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD2);
            ctx->state = ENTER_UNDERGROUND_CONFIRM_COMMS;
        }
        break;
    case ENTER_UNDERGROUND_CONFIRM_COMMS:
        switch (Menu_ProcessInputAndHandleExit(ctx->menu, HEAP_ID_FIELD2)) {
        case MENU_YES:
            Window_EraseMessageBox(&ctx->window, FALSE);
            Window_Remove(&ctx->window);
            ctx->state = ENTER_UNDERGROUND_SAVE;
            break;
        case MENU_CANCEL:
            Window_EraseMessageBox(&ctx->window, FALSE);
            Window_Remove(&ctx->window);
            ctx->state = ENTER_UNDERGROUND_CANCEL;
        }
        break;
    case ENTER_UNDERGROUND_SAVE:
        if (SaveData_OverwriteCheck(fieldSystem->saveData)) {
            ScriptManager_Start(task, SCRIPT_ID(COMMON_SCRIPTS, 34), NULL, NULL);
        } else {
            Underground_SetGiftPenaltyPrimedFlag(fieldSystem->saveData);
            ctx->saveInfoWin = SaveInfoWindow_New(fieldSystem, HEAP_ID_FIELD2, BG_LAYER_MAIN_3);
            SaveInfoWindow_Draw(ctx->saveInfoWin);
            ctx->saveResult = 0;
            ScriptManager_Start(task, SCRIPT_ID(COMMON_SCRIPTS, 5), NULL, &ctx->saveResult);
        }

        ctx->state = ENTER_UNDERGROUND_CHECK_SAVE_RESULT;
        break;
    case ENTER_UNDERGROUND_CHECK_SAVE_RESULT:
        if (SaveData_OverwriteCheck(fieldSystem->saveData)) {
            ctx->state = ENTER_UNDERGROUND_CANCEL;
        } else {
            SaveInfoWindow_Erase(ctx->saveInfoWin);
            SaveInfoWindow_Free(ctx->saveInfoWin);

            if (ctx->saveResult == 0) {
                ctx->state = ENTER_UNDERGROUND_CANCEL;
            } else {
                ctx->state = ENTER_UNDERGROUND_FADE_OUT_BGM;
            }
        }
        break;
    case ENTER_UNDERGROUND_CANCEL:
        MapObjectMan_UnpauseAllMovement(fieldSystem->mapObjMan);
        Heap_Free(ctx);
        return TRUE;
    case ENTER_UNDERGROUND_FADE_OUT_BGM:
        Sound_FadeOutBGM(0, 30);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_HOLE_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_ENTER_START)) {
            ctx->state++;
        }
        break;
    case ENTER_UNDERGROUND_FINISH_MAP:
        FieldTransition_FinishMap(task);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_LOAD_UNDERGROUND:
        fieldSystem->mapLoadType = MAP_LOAD_TYPE_UNDERGROUND;
        Overlay_LoadByID(FS_OVERLAY_ID(underground), OVERLAY_LOAD_ASYNC);
        CommManUnderground_InitUnderground(fieldSystem);
        FieldTask_ChangeMapToLocation(task, ctx->mapHeaderID, WARP_ID_NONE, ctx->destX, ctx->destZ, DIR_SOUTH);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        Sound_SetScene(SOUND_SCENE_NONE);
        FieldBGM_ClearOverride(fieldSystem);
        FieldTransition_StartMap(task);
        ctx->state++;
        break;
    case ENTER_UNDERGROUND_DESCEND_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_ENTER_ARRIVE)) {
            CommManUnderground_EnterUnderground();
            fieldSystem->ugTopScreenCtx = UndergroundTopScreen_StartTask(fieldSystem);
            BrightnessController_StartTransition(30, 0, -16, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ, BRIGHTNESS_SUB_SCREEN);
            ctx->state++;
        }
        break;
    case ENTER_UNDERGROUND_END:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN)) {
            SecretBases_SetEntranceGraphicsEnabled(TRUE);
            Heap_Free(ctx);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL FieldTask_MapChangeFromUnderground(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    MapChangeUndergroundContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case EXIT_UNDERGROUND_INIT:
        SecretBases_SetEntranceGraphicsEnabled(FALSE);
        sub_0204FCD8();
        UndergroundTopScreen_EndTask(fieldSystem->ugTopScreenCtx);
        BrightnessController_StartTransition(30, -16, 0, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_SUB_SCREEN);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_FADE_OUT_BGM:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN)) {
            if (fieldSystem->ugTopScreenCtx == NULL && !CommSys_IsInitialized()) {
                Sound_FadeOutBGM(0, 30);
                ctx->state++;
            }
        }
        break;
    case EXIT_UNDERGROUND_ASCEND_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_EXIT_START)) {
            ctx->state++;
        }
        break;
    case EXIT_UNDERGROUND_FINISH_MAP:
        FieldTransition_FinishMap(task);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_LOAD_OVERWORLD:
        fieldSystem->mapLoadType = MAP_LOAD_TYPE_OVERWORLD;
        Overlay_UnloadByID(FS_OVERLAY_ID(underground));
        FieldTask_ChangeMapToLocation(task, ctx->mapHeaderID, WARP_ID_NONE, ctx->destX, ctx->destZ, DIR_SOUTH);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_START_MAP:
        if (Sound_IsFadeActive()) {
            break;
        }

        Sound_SetScene(SOUND_SCENE_NONE);
        sub_0204AB44(fieldSystem);
        FieldTransition_StartMap(task);
        ctx->state++;
        break;
    case EXIT_UNDERGROUND_HOLE_ANIM:
        if (FieldTask_StartUndergroundMapTransition(task, UG_MAP_TRANSITION_EXIT_ARRIVE)) {
            ctx->state++;
        }
        break;
    case EXIT_UNDERGROUND_END:
        Heap_Free(ctx);
        return TRUE;
    }

    return FALSE;
}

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

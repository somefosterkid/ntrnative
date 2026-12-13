#include "field_move_tasks.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field/map_load.h"
#include "generated/badges.h"
#include "generated/journal_location_events.h"
#include "generated/object_events_gfx.h"

#include "struct_decls/map_object.h"
#include "struct_defs/struct_020711C8.h"

#include "applications/town_map/main.h"
#include "field/field_system.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay005/ov5_021F101C.h"
#include "overlay006/field_warp.h"
#include "overlay006/hm_cut_in.h"

#include "field_map_change.h"
#include "field_overworld_state.h"
#include "field_task.h"
#include "heap.h"
#include "inlines.h"
#include "journal.h"
#include "map_header.h"
#include "map_object.h"
#include "map_tile_behavior.h"
#include "persisted_map_features_init.h"
#include "player_avatar.h"
#include "player_move.h"
#include "save_player.h"
#include "script_manager.h"
#include "spawn_locations.h"
#include "start_menu.h"
#include "system_flags.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "unk_0203C954.h"
#include "unk_0203D1B8.h"
#include "unk_020711C8.h"
#include "vars_flags.h"

#define FIELD_MOVE_FLAG(move) (1 << (move))

enum FlyState {
    FLY_STATE_START_CUT_IN = 0,
    FLY_STATE_MAIN,
};

typedef struct {
    FieldMoveTask task;
    FieldMoveErrContext error;
} FieldMoveTaskOrError;

typedef struct {
    u32 magicNumber;
    MapObject *mapObj;
    FieldMovePokemon fieldMoveMon;
} FieldMoveTaskData;

static void FieldMoves_CanUseSurfDistortionWorld(FieldSystem *fieldSystem, FieldMoveContext *param1);

static enum FieldMoveError FieldMoves_CheckFly(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetSelectFlyDestinationTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

static enum FieldMoveError FieldMoves_CheckTeleport(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetTeleportTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_TeleportTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckSurf(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetSurfTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_SurfTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckWaterfall(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetWaterfallTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_WaterfallTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckRockClimb(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetRockClimbTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_RockClimbTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckFlash(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetFlashTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_FlashTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckDefog(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetDefogTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_DefogTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckRockSmash(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetRockSmashTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_RockSmashTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckStrength(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetStrengthTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_StrengthTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckDig(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetDigTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_DigTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckSweetScent(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetSweetScentTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

static enum FieldMoveError FieldMoves_CheckChatter(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetChatterTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_ChatterTask(FieldTask *taskMan);

static enum FieldMoveError FieldMoves_CheckCut(const FieldMoveContext *fieldMoveContext);
static void FieldMoves_SetCutTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);
static BOOL FieldMoves_CutTask(FieldTask *taskMan);

extern const FieldMoveTaskOrError fieldMoveTaskOrError[13];

static inline BOOL FieldMoves_IsMoveUsable(const FieldMoveContext *fieldMoveContext, enum FieldMoveList fieldMove)
{
    if ((fieldMoveContext->usableMoves & FIELD_MOVE_FLAG(fieldMove)) != 0) {
        return TRUE;
    }

    return FALSE;
}

static inline BOOL PlayerHasRequiredBadge(const FieldMoveContext *fieldMoveContext, enum Badge badge)
{
    return TrainerInfo_HasBadge(SaveData_GetTrainerInfo(fieldMoveContext->fieldSystem->saveData), badge);
}

static inline BOOL PlayerTravellingWithPartner(const FieldMoveContext *fieldMoveContext)
{
    return SystemFlag_CheckHasPartner(SaveData_GetVarsFlags(fieldMoveContext->fieldSystem->saveData));
}

static inline BOOL PlayerInSafariZoneOrPalPark(const FieldMoveContext *fieldMoveContext)
{
    if ((SystemFlag_CheckSafariGameActive(SaveData_GetVarsFlags(fieldMoveContext->fieldSystem->saveData)) == TRUE)
        || (SystemFlag_CheckInPalPark(SaveData_GetVarsFlags(fieldMoveContext->fieldSystem->saveData)) == TRUE)) {
        return TRUE;
    }

    return FALSE;
}

static inline BOOL PlayerInPalPark(const FieldMoveContext *fieldMoveContext)
{
    if (SystemFlag_CheckInPalPark(SaveData_GetVarsFlags(fieldMoveContext->fieldSystem->saveData)) == TRUE) {
        return TRUE;
    }

    return FALSE;
}

static inline BOOL PlayerOutsideLinkRoom(const FieldMoveContext *fieldMoveContext)
{
    if ((fieldMoveContext->fieldSystem->mapLoadType == MAP_LOAD_TYPE_COLOSSEUM) || (fieldMoveContext->fieldSystem->mapLoadType == MAP_LOAD_TYPE_UNION)) {
        return FALSE;
    }

    return TRUE;
}

FlyContext *FlyContext_New(enum HeapID heapID, FieldSystem *fieldSystem, Pokemon *mon, u16 mapID, s16 x, s16 z);

BOOL FieldMoves_FlyTask(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    FlyContext *ctx = FieldTask_GetEnv(task);

    switch (ctx->state) {
    case FLY_STATE_START_CUT_IN:
        ctx->cutInTask = HMCutIn_StartTask(ctx->fieldSystem, TRUE, ctx->mon, PlayerAvatar_GetGender(ctx->fieldSystem->playerAvatar));
        ctx->state++;
        break;
    case FLY_STATE_MAIN:
        if (!HMCutIn_IsFinished(ctx->cutInTask)) {
            break;
        }

        HMCutIn_EndTask(ctx->cutInTask);

        u16 destination = GetSpawnIdByMapAndCoords(ctx->mapID, ctx->x, ctx->z);
        GF_ASSERT(destination != MAP_HEADER_EVERYWHERE);

        Location location;
        Location_InitFly(destination, &location);
        FieldTask_ChangeMapChangeFly(task, location.mapHeaderID, WARP_ID_NONE, location.x, location.z, DIR_SOUTH);

        Heap_Free(ctx);
    }

    return FALSE;
}

void *FieldMove_GetTaskOrError(u16 taskOrError, u16 fieldMove);

void FieldMoves_SetUsableMoves(FieldSystem *fieldSystem, FieldMoveContext *fieldMoveContext);

void FieldMoves_CanUseSurfDistortionWorld(FieldSystem *fieldSystem, FieldMoveContext *fieldMoveContext);

FieldMoveTaskData *FieldMoves_AllocateTaskData(const FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

void FieldMoves_FreeTaskData(FieldMoveTaskData *taskData);

enum FieldMoveError FieldMoves_CheckCut(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetCutTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_CutTask(FieldTask *taskMan);

enum FieldMoveError FieldMoves_CheckFly(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetSelectFlyDestinationTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

enum FieldMoveError FieldMoves_CheckSurf(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetSurfTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_SurfTask(FieldTask *taskMan);

enum FieldMoveError FieldMoves_CheckStrength(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetStrengthTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_StrengthTask(FieldTask *param0);

enum FieldMoveError FieldMoves_CheckDefog(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetDefogTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_DefogTask(FieldTask *taskMan);

enum FieldMoveError FieldMoves_CheckRockSmash(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetRockSmashTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_RockSmashTask(FieldTask *taskMan);

enum FieldMoveError FieldMoves_CheckWaterfall(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetWaterfallTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_WaterfallTask(FieldTask *param0);

enum FieldMoveError FieldMoves_CheckRockClimb(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetRockClimbTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_RockClimbTask(FieldTask *taskMan);

enum FieldMoveError FieldMoves_CheckFlash(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetFlashTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_FlashTask(FieldTask *taskMan);

enum FieldMoveError FieldMoves_CheckTeleport(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetTeleportTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_TeleportTask(FieldTask *task);

enum FieldMoveError FieldMoves_CheckDig(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetDigTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_DigTask(FieldTask *task);

enum FieldMoveError FieldMoves_CheckSweetScent(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetSweetScentTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

enum FieldMoveError FieldMoves_CheckChatter(const FieldMoveContext *fieldMoveContext);

void FieldMoves_SetChatterTask(FieldMovePokemon *fieldMoveMon, const FieldMoveContext *fieldMoveContext);

BOOL FieldMoves_ChatterTask(FieldTask *taskMan);

#include "overlay006/field_warp.h"

#include <nitro.h>
#include <string.h>

#include "generated/journal_location_events.h"

#include "field/field_system.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021F0EB0.h"
#include "overlay006/hm_cut_in.h"

#include "field_map_change.h"
#include "field_move_tasks.h"
#include "field_overworld_state.h"
#include "field_task.h"
#include "heap.h"
#include "journal.h"
#include "location.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "spawn_locations.h"
#include "unk_020655F4.h"

enum FieldWarpStateResult {
    STATE_RESULT_NEXT_STATE = 0,
    STATE_RESULT_REPEAT_STATE,
    STATE_RESULT_END_TASK,
};

typedef enum FieldWarpStateResult (*FieldWarpStateFunc)(FieldTask *, FieldSystem *, FieldWarp *);

FieldWarp *FieldWarp_New(enum HeapID heapID, u32 size);
void CreateJournalEntryForTeleport(FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult StartWarpOutSpinning(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult StartFadeOut(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult FinishFadeOut(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult ChangeMap(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult StartFadeIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult FinishFadeIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult SlowDownWarpInSpinning(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult FinishWarpInAnimation(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult StartFieldMoveCutIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);
enum FieldWarpStateResult FinishFieldMoveCutIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

extern const FieldWarpStateFunc sEscapeRopeStates[4];

extern const FieldWarpStateFunc sFieldWarpFadeInStates[4];

extern const FieldWarpStateFunc sDigTeleportStates[6];

extern const MapObjectAnimCmd sWarpFastSpinningAnimation[5];

extern const MapObjectAnimCmd sFadeOutWarpAnimation[25];

extern const MapObjectAnimCmd sFadeInWarpAnimation[26];

FieldWarp *FieldWarp_InitEscapeRope(FieldSystem *fieldSystem, enum HeapID heapID);

BOOL FieldWarp_EscapeRopeFadeOut(FieldTask *task)
{
    enum FieldWarpStateResult stateResult;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    FieldWarp *fieldWarp = FieldTask_GetEnv(task);

    do {
        stateResult = sEscapeRopeStates[fieldWarp->state](task, fieldSystem, fieldWarp);

        if (stateResult == STATE_RESULT_END_TASK) {
            Heap_Free(fieldWarp);
        }
    } while (stateResult == STATE_RESULT_REPEAT_STATE);

    return FALSE;
}

enum FieldWarpStateResult StartWarpOutSpinning(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp)
{
    fieldWarp->unk_14 = ov5_021F0EB0(fieldSystem, HEAP_ID_FIELD1);
    ov5_021F0F10(fieldWarp->unk_14, 1, FX32_CONST(-150), 15);
    fieldWarp->animationTask = MapObject_StartAnimation(fieldWarp->player, sFadeOutWarpAnimation);
    fieldWarp->state++;

    switch (fieldWarp->warpType) {
    case FIELD_WARP_TYPE_ESCAPE_ROPE:
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2_sseq);
        break;
    case FIELD_WARP_TYPE_DIG:
        Sound_PlayEffect(SEQ_SE_DP_KAIDAN2_sseq);
        break;
    case FIELD_WARP_TYPE_TELEPORT:
        Sound_PlayEffect(SEQ_SE_DP_TELE_sseq);
        break;
    }

    return STATE_RESULT_NEXT_STATE;
}

enum FieldWarpStateResult StartFadeOut(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp)
{
    if (!MapObject_HasAnimationEnded(fieldWarp->animationTask)) {
        return STATE_RESULT_NEXT_STATE;
    }

    MapObject_FinishAnimation(fieldWarp->animationTask);

    fieldWarp->animationTask = MapObject_StartAnimation(fieldWarp->player, sWarpFastSpinningAnimation);
    fieldWarp->animationDelay++;

    if (fieldWarp->animationDelay < 8) {
        return STATE_RESULT_NEXT_STATE;
    }

    if (fieldWarp->warpType == FIELD_WARP_TYPE_TELEPORT) {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD1);
    } else {
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 6, 1, HEAP_ID_FIELD1);
    }

    fieldWarp->state++;
    return STATE_RESULT_NEXT_STATE;
}

enum FieldWarpStateResult FinishFadeOut(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp)
{
    if (MapObject_HasAnimationEnded(fieldWarp->animationTask) == TRUE) {
        MapObject_FinishAnimation(fieldWarp->animationTask);
        fieldWarp->animationTask = MapObject_StartAnimation(fieldWarp->player, sWarpFastSpinningAnimation);
    }

    if (!IsScreenFadeDone()) {
        return STATE_RESULT_NEXT_STATE;
    }

    MapObject_FinishAnimation(fieldWarp->animationTask);
    ov5_021F0EFC(fieldWarp->unk_14);

    fieldWarp->state++;

    return STATE_RESULT_REPEAT_STATE;
}

enum FieldWarpStateResult ChangeMap(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp)
{
    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

    if (fieldWarp->warpType == FIELD_WARP_TYPE_TELEPORT) {
        Location location;

        u16 warpId = FieldOverworldState_GetBlackOutWarpId(fieldState);
        Location_InitFly(warpId, &location);
        FieldTask_ChangeMapByFieldWarp(task, &location, fieldWarp->warpType);
    } else {
        Location *location = FieldOverworldState_GetExitLocation(fieldState);
        FieldTask_ChangeMapByFieldWarp(task, location, fieldWarp->warpType);
    }

    return STATE_RESULT_END_TASK;
}

FieldWarp *FieldWarp_InitFadeIn(FieldSystem *fieldSystem, enum HeapID heapID, enum FieldWarpType warpType);

BOOL FieldWarp_FadeIn(FieldTask *task);

void CreateJournalEntryForTeleport(FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult StartFadeIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult FinishFadeIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult SlowDownWarpInSpinning(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult FinishWarpInAnimation(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

FieldWarp *FieldWarp_InitDig(FieldSystem *fieldSystem, Pokemon *mon, enum HeapID heapID);

BOOL FieldWarp_DigFadeOut(FieldTask *task);

enum FieldWarpStateResult StartFieldMoveCutIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult FinishFieldMoveCutIn(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

FieldWarp *FieldWarp_InitTeleport(FieldSystem *fieldSystem, Pokemon *mon, enum HeapID heapID);

BOOL FieldWarp_TeleportFadeOut(FieldTask *task);

FieldWarp *FieldWarp_New(enum HeapID heapID, u32 size);

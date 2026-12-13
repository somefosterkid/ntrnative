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

BOOL FieldWarp_EscapeRopeFadeOut(FieldTask *task);

enum FieldWarpStateResult StartWarpOutSpinning(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult StartFadeOut(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult FinishFadeOut(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

enum FieldWarpStateResult ChangeMap(FieldTask *task, FieldSystem *fieldSystem, FieldWarp *fieldWarp);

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

BOOL FieldWarp_TeleportFadeOut(FieldTask *task)
{
    enum FieldWarpStateResult stateResult;
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    FieldWarp *fieldWarp = FieldTask_GetEnv(task);

    do {
        stateResult = sDigTeleportStates[fieldWarp->state](task, fieldSystem, fieldWarp);

        if (stateResult == STATE_RESULT_END_TASK) {
            Heap_Free(fieldWarp);
        }
    } while (stateResult == STATE_RESULT_REPEAT_STATE);

    return FALSE;
}

FieldWarp *FieldWarp_New(enum HeapID heapID, u32 size)
{
    FieldWarp *fieldWarp = Heap_AllocAtEnd(heapID, size);

    GF_ASSERT(fieldWarp != NULL);
    memset(fieldWarp, 0, size);
    return fieldWarp;
}

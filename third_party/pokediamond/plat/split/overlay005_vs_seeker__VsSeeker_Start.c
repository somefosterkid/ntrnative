#include "overlay005/vs_seeker.h"

#include <nitro.h>
#include <string.h>

#include "constants/vs_seeker.h"
#include "generated/movement_actions.h"
#include "generated/movement_types.h"
#include "generated/trainer_types.h"
#include "generated/trainers.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021DFB54.h"

#include "bag.h"
#include "field_task.h"
#include "heap.h"
#include "map_header_data.h"
#include "map_object.h"
#include "math_util.h"
#include "player_avatar.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "system_vars.h"
#include "unk_020655F4.h"
#include "vars_flags.h"

#define VS_SEEKER_SEARCH_RADIUS_LEFT  7
#define VS_SEEKER_SEARCH_RADIUS_RIGHT 7
#define VS_SEEKER_SEARCH_RADIUS_UP    7
#define VS_SEEKER_SEARCH_RADIUS_DOWN  6

#define VS_SEEKER_MAX_BATTERY    100
#define VS_SEEKER_REMATCH_CHANCE 50

#define VS_SEEKER_MAX_REMATCHES     6
#define VS_SEEKER_REMATCH_DATA_NONE 0xFFFF
#define VS_SEEKER_REMATCH_DATA_END  0

// Number of steps for which the rematches are available
// until the Vs. Seeker has to be used again
#define VS_SEEKER_MAX_NUM_ACTIVE_STEPS 100

#define VS_SEEKER_REMATCH_DATA_INDEX_NONE 0xFF

#define NoUniqueRematches(trainerID) { trainerID, trainerID, VS_SEEKER_REMATCH_DATA_END, VS_SEEKER_REMATCH_DATA_END, VS_SEEKER_REMATCH_DATA_END, VS_SEEKER_REMATCH_DATA_END }

enum VsSeekerUsability {
    VS_SEEKER_USABILITY_NO_BATTERY = 0,
    VS_SEEKER_USABILITY_NO_TRAINERS,
    VS_SEEKER_USABILITY_OK,
};

enum VsSeekerState {
    VS_SEEKER_STATE_WAIT_FOR_NPCS = 0,
    VS_SEEKER_STATE_CHECK_USABILITY,
    VS_SEEKER_STATE_START,
    VS_SEEKER_STATE_WAIT_FOR_PLAYER_ANIM,
    VS_SEEKER_STATE_PICK_REMATCH_TRAINERS,
    VS_SEEKER_STATE_WAIT_FOR_REMATCH_ANIMS,
    VS_SEEKER_STATE_WAIT_FOR_VS_SEEKER_SFX,
    VS_SEEKER_STATE_NO_BATTERY,
    VS_SEEKER_STATE_NO_TRAINERS,
    VS_SEEKER_STATE_DONE,
};

enum VsSeeker2v2TrainerSearchMode {
    VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_CHECK = 0,
    VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_SET,
};

typedef struct VsSeekerRematchData {
    u16 trainerIDs[VS_SEEKER_MAX_REMATCHES];
} VsSeekerRematchData;

typedef struct VsSeekerSystem {
    enum VsSeekerState state;
    FieldSystem *fieldSystem;
    VarsFlags *varsFlags;
    const VsSeekerRematchData *rematchData;
    MapObject *trainers[64];
    u16 numVisibleTrainers;
    u16 numActiveAnimations;
    u16 *result;
    StringTemplate *template;
} VsSeekerSystem;

BOOL VsSeeker_ExecuteTask(FieldTask *taskMan);

void VsSeeker_Start(FieldTask *taskMan, StringTemplate *template, u16 *outResult)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    VsSeekerSystem *vsSeeker = Heap_Alloc(HEAP_ID_FIELD1, sizeof(VsSeekerSystem));

    if (vsSeeker == NULL) {
        GF_ASSERT(FALSE);
        return;
    }

    memset(vsSeeker, 0, sizeof(VsSeekerSystem));

    vsSeeker->fieldSystem = fieldSystem;
    vsSeeker->varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    vsSeeker->result = outResult;
    vsSeeker->template = template;

    FieldTask_InitCall(taskMan, VsSeeker_ExecuteTask, vsSeeker);
    return;
}

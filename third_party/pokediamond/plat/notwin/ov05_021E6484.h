/* D/P overlay 5 surf field task (asm file ov05_021E6484, FieldTask_UseSurf: no Platinum twin): the task environment and the mon ride
 * cut-in helpers it calls. The layout is the same as Platinum's SurfTaskEnv (offsets from the D/P asm: state 0x00, direction 0x04,
 * counter 0x08, monRideTask 0x0C, fieldSystem 0x1C, playerAvatar 0x20, playerObject 0x24, surf mount anim manager 0x28). */
#ifndef DP_NOTWIN_OV05_021E6484_H
#define DP_NOTWIN_OV05_021E6484_H

#include "field/field_system_decl.h"
#include "overlay005/ov5_021F2850.h"
#include "overlay005/surf_mount_renderer.h"

#include "field_task.h"
#include "map_object.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "pokemon.h"
#include "sys_task.h"

typedef struct MonRideTask {
    BOOL playCutIn;
    int playerGender;
    Pokemon *partyMon;
    SysTask *HMCutInTask;
} MonRideTask;

typedef struct SurfTaskEnv {
    int state;
    int direction;
    int counter;
    MonRideTask monRideTask;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    OverworldAnimManager *surfMount;
} SurfTaskEnv;

void NewMonRideCutIn(FieldSystem *fieldSystem, MonRideTask *monRideTask);
BOOL CheckMonRideCutInFinished(MonRideTask *monRideTask);
void PlayerAvatar_Redraw(PlayerAvatar *playerAvatar, int sprite);
void MonRideTaskEnv_Free(void *taskEnv);

#endif /* DP_NOTWIN_OV05_021E6484_H */

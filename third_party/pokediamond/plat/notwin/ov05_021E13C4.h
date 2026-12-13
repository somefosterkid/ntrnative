/* D/P overlay 5 Vs. Seeker field task (asm file ov05_021E1374, ov05_021E13C4: no Platinum twin): the task environment. Same layout as
 * Platinum's (static) VsSeekerSystem; offsets in the D/P asm: state 0x00, fieldSystem 0x04, varsFlags 0x08, rematchData 0x0C,
 * trainers 0x10, result 0x114, template 0x118. */
#ifndef DP_NOTWIN_OV05_021E13C4_H
#define DP_NOTWIN_OV05_021E13C4_H

#include "field/field_system_decl.h"

#include "map_object.h"
#include "string_template.h"
#include "sys_task.h"
#include "vars_flags.h"

typedef struct VsSeekerRematchData {
    u16 trainerIDs[6];
} VsSeekerRematchData;

typedef struct VsSeekerSystem {
    int state;
    FieldSystem *fieldSystem;
    VarsFlags *varsFlags;
    const VsSeekerRematchData *rematchData;
    MapObject *trainers[64];
    u16 numVisibleTrainers;
    u16 numActiveAnimations;
    u16 *result;
    StringTemplate *template;
    SysTask *playerStateTask;
} VsSeekerSystem;

#endif

#include "overlay006/lake_guardian_containment_units.h"

#include <nitro.h>

#include "field/field_system.h"
#include "overlay005/map_prop_animation.h"

#include "field_task.h"
#include "system_flags.h"
#include "vars_flags.h"

#include "res/field/props/models/prop_models.naix"

BOOL Task_DeactivateContainmentUnits(FieldTask *task);

void LakeGuardianContainmentUnit_InitAnimations(FieldSystem *fieldSystem);

void LakeGuardianContainmentUnit_Deactivate(FieldSystem *fieldSystem)
{
    FieldTask_InitCall(fieldSystem->task, Task_DeactivateContainmentUnits, NULL);
}

BOOL Task_DeactivateContainmentUnits(FieldTask *task);

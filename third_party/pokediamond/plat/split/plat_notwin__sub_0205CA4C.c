#include "pch/global_pch.h"
/* D/P TrainerEncounter_StartApproachingTrainerTask: the D/P task has no fieldSystem argument (7 args) */
#include "trainer_encounter.h"

SysTask *StartApproachingTrainerTask(MapObject *mapObj, PlayerAvatar *playerAvatar, int direction, int sightRange, int unused, int approachType, int approachNum);

SysTask *TrainerEncounter_StartApproachingTrainerTask_DP(MapObject *mapObj, PlayerAvatar *playerAvatar, int direction, int sightRange, int unused, int approachType, int approachNum)
{
    return StartApproachingTrainerTask(mapObj, playerAvatar, direction, sightRange, unused, approachType, approachNum);
}

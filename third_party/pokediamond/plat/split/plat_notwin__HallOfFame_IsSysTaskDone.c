/* HallOfFame_IsSysTaskDone: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/hall_of_fame_dp.h"

BOOL HallOfFame_IsSysTaskDone(HallOfFameMan *hallOfFameMan, int taskID)
{
    return hallOfFameMan->tasks[taskID] == NULL;
}

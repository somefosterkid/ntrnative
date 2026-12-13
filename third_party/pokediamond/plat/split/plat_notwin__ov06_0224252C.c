/* ov06_0224252C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_0224249C.h"
#include "constants/heap.h"
#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "persisted_map_features.h"
#include "savedata_misc.h"

u8 CanalaveGym_CheckIfPlatformInPositionB(const u8 index, const int platformStates);
extern const DPSlidingBag ov06_0224F8B8[DP_SLIDING_BAG_COUNT];
extern const DPSlidingBagRangePair ov06_0224F918[DP_SLIDING_BAG_COUNT];
BOOL LoadFurniturePropModel(FieldTask *task);
void CanalaveGym_TogglePlatformState(u8 index, u32 *platformStates);

void ov06_0224252C(DPSlidingBagGym *gym, u8 index)
{
    u32 *bagStates = PersistedMapFeatures_GetBuffer(MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(gym->fieldSystem)), 4);
    DPSlidingBagTask *task = Heap_AllocAtEnd(HEAP_ID_FIELD, sizeof(DPSlidingBagTask));
    BOOL wasAtB;

    task->state = 0;
    gym->movingBag = index;
    wasAtB = CanalaveGym_CheckIfPlatformInPositionB(index, *bagStates);
    CanalaveGym_TogglePlatformState(index, bagStates);

    if (wasAtB) {
        gym->moveAnimCode = 5;
        gym->moveTargetX = (ov06_0224F8B8[index].tileXA << 16) + (2 << 16);
        gym->bagTileX[index] = ov06_0224F8B8[index].tileXA;
        gym->bagRanges[index] = &ov06_0224F918[index].positionA;
    } else {
        gym->moveAnimCode = 4;
        gym->moveTargetX = (ov06_0224F8B8[index].tileXB << 16) + (4 << 15);
        gym->bagTileX[index] = ov06_0224F8B8[index].tileXB;
        gym->bagRanges[index] = &ov06_0224F918[index].positionB;
    }

    FieldSystem_CreateTask(gym->fieldSystem, LoadFurniturePropModel, task);
}

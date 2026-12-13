#include <nitro.h>

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/map_prop.h"

#include "field_system.h"
#include "heap.h"
#include "notwin/ov06_0224249C.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "savedata_misc.h"

u8 CanalaveGym_CheckIfPlatformInPositionB(const u8 index, const int platformStates);

extern const DPSlidingBagStop ov06_0224F834[DP_SLIDING_BAG_STOP_COUNT];
extern const DPSlidingBag ov06_0224F8B8[DP_SLIDING_BAG_COUNT];
extern const DPSlidingBagRangePair ov06_0224F918[DP_SLIDING_BAG_COUNT];

u8 ov06_0224249C(DPSlidingBagGym *gym, int direction);

void Villa_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

BOOL FieldSystem_TrySetVillaFurnitureScript(FieldSystem *fieldSystem, int tileX, int tileZ, int direction, BOOL *blocked)
{
    int i, j;
    DPSlidingBagGym *gym = fieldSystem->unk_04->dynamicMapFeaturesData;

    for (i = 0; i < DP_SLIDING_BAG_COUNT; i++) {
        if (tileZ == ov06_0224F8B8[i].tileZ) {
            const DPSlidingBagRange *range = gym->bagRanges[i]->ranges;

            for (j = 0; j < 2; j++) {
                if (range[j].length == 0) {
                    break;
                }

                if (range[j].start <= tileX && tileX < range[j].start + range[j].length) {
                    *blocked = TRUE;
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

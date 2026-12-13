/* D/P ov06 no-twin structs (o6y): the D/P sliding-bag gym state (dynamicMapFeaturesData of ov06_0224249C..ov06_022426F4) */
#ifndef DP_NOTWIN_OV06_0224249C_H
#define DP_NOTWIN_OV06_0224249C_H

#include <nitro.h>

#include "field/field_system.h"

#define DP_SLIDING_BAG_COUNT 12
#define DP_SLIDING_BAG_STOP_COUNT 15

typedef struct DPSlidingBagRange {
    u8 start;
    u8 length;
} DPSlidingBagRange;

typedef struct DPSlidingBagRanges {
    DPSlidingBagRange ranges[2];
} DPSlidingBagRanges;

typedef struct DPSlidingBagRangePair {
    DPSlidingBagRanges positionA;
    DPSlidingBagRanges positionB;
} DPSlidingBagRangePair;

typedef struct DPSlidingBag {
    u32 modelID;
    u8 tileZ;
    u8 tileXA;
    u8 tileXB;
} DPSlidingBag;

typedef struct DPSlidingBagStop {
    u8 tileX;
    u8 tileZ;
    u8 atPositionB;
    u8 bagIndex;
} DPSlidingBagStop;

typedef struct DPSlidingBagGym {
    FieldSystem *fieldSystem;
    u8 propIndices[DP_SLIDING_BAG_COUNT];
    u8 bagTileX[DP_SLIDING_BAG_COUNT];
    u8 movingBag;
    fx32 moveTargetX;
    int moveAnimCode;
    const DPSlidingBagRanges *bagRanges[DP_SLIDING_BAG_COUNT];
} DPSlidingBagGym;

typedef struct DPSlidingBagTask {
    int state;
} DPSlidingBagTask;

#endif /* DP_NOTWIN_OV06_0224249C_H */

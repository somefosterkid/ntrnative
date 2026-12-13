#include "ov06_area_light_cycle.h"

#include "global.h"

#include "heap.h"

AreaLightCycle *ov06_0223B71C(enum HeapID heapID, FieldSystem *fieldSystem) {
    AreaLightCycle *cycle = Heap_Alloc(heapID, sizeof(AreaLightCycle));

    memset(cycle, 0, sizeof(AreaLightCycle));
    cycle->fieldSystem = fieldSystem;
    cycle->state = 0;

    return cycle;
}

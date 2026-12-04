#include "global.h"

#include "unk_0203BA5C.h"

s32 sub_0203BB50(u32 mapNo);

s32 sub_0203BB50(u32 mapNo) {
    u32 i;

    for (i = 0; i < SPAWN_MAPS_COUNT; i++) {
        if (mapNo == sSpawnMaps[i].flyPointMapNo) {
            return i + 1;
        }
    }
    return 0;
}

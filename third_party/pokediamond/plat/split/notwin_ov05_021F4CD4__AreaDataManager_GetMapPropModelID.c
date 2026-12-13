#include <nitro.h>

typedef struct AreaDataManagerDP {
    u8 unk_00[0x8BC];
    u16 *mapPropModelIDs;
} AreaDataManagerDP;

int AreaDataManager_GetMapPropModelID(const AreaDataManagerDP *areaDataManager, const int index)
{
    return areaDataManager->mapPropModelIDs[index];
}

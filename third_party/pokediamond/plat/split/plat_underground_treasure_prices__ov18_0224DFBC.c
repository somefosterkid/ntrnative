#include "underground/treasure_prices.h"

#include <nitro.h>
#include <string.h>

#include "generated/sphere_types.h"

#include "underground/defs.h"
#include "underground/mining.h"

extern const SpherePrice sTreasurePrices[];

u8 Treasure_GetSpherePriceType(int treasureID)
{
    return sTreasurePrices[treasureID].sphereType;
}

u8 Treasure_GetSpherePriceMinSize(int treasureID)
{
    return sTreasurePrices[treasureID].minSize;
}

u8 Treasure_GetSpherePriceMaxSize(int treasureID);

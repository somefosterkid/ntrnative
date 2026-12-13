#include "underground/trap_prices.h"

#include <nitro.h>
#include <string.h>

#include "generated/sphere_types.h"
#include "generated/traps.h"

#include "underground/defs.h"

extern const SpherePrice sTrapPrices[];

const u8 Trap_GetSpherePriceType(const enum Trap trapID)
{
    return sTrapPrices[trapID].sphereType;
}

const u8 Trap_GetSpherePriceMinSize(const enum Trap trapID);

const u8 Trap_GetSpherePriceMaxSize(const enum Trap trapID);

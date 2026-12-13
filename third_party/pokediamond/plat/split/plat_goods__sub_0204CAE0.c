#include "goods.h"

#include <nitro.h>
#include <string.h>

#include "generated/goods.h"
#include "generated/sphere_types.h"

#include "underground/defs.h"

#include "res/text/bank/underground_records.h"

typedef struct GoodData {
    u8 width;
    u8 depth;
    u8 collision[MAX_GOOD_WIDTH * MAX_GOOD_DEPTH];
    SpherePrice spherePrice;
    int moneyPrice;
    int interactMessageID;
    u8 natDexRequired;
    u8 ungiftable;
} GoodData;

// clang-format off
extern const GoodData sGoodData[];
// clang-format on

u8 Good_GetWidth(enum Good goodID);

u8 Good_GetDepth(enum Good goodID);

const u8 *Good_GetCollision(enum Good goodID);

u8 Good_GetSpherePriceType(enum Good goodID);

u8 Good_GetSpherePriceMinSize(enum Good goodID);

u8 Good_GetSpherePriceMaxSize(enum Good goodID);

int Good_GetMoneyPrice(enum Good goodID)
{
    return sGoodData[goodID].moneyPrice;
}

int Good_GetInteractMessageID(enum Good goodID)
{
    return sGoodData[goodID].interactMessageID;
}

BOOL Good_IsNatDexRequired(enum Good goodID)
{
    return sGoodData[goodID].natDexRequired;
}

BOOL Good_IsUngiftable(enum Good goodID)
{
    return sGoodData[goodID].ungiftable;
}

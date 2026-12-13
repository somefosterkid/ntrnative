/* CheckPatchContinueChain: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "math_util.h"

BOOL CheckPatchContinueChain(const u8 patchRing, const int battleResult)
{
    u8 *rates;
    u8 ratesUnused[4] = { 32, 24, 16, 8 };
    u8 ratesNormal[4] = { 88, 68, 48, 28 };
    u8 ratesBoosted[4] = { 98, 78, 58, 38 };
    u16 r;

    if (battleResult == 1) {
        rates = ratesNormal;
    } else if (battleResult == 4) {
        rates = ratesBoosted;
    }

    r = LCRNG_Next() / 656;
    GF_ASSERT(r < 100);

    if (r < rates[patchRing]) {
        return TRUE;
    }
    return FALSE;
}

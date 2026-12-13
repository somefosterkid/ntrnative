/* sub_0202AA58: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "struct_defs/special_encounter.h"

#include "../notwin/sub_0202AA40.h"

void sub_0202AA58(SpecialEncounter *speEnc, const u8 roamerId, const u8 routeIndex)
{
    GF_ASSERT(roamerId < 3);
    ((UnkStruct_sub_0202AA58 *)speEnc)->roamerRouteIndexes[roamerId] = routeIndex;
}

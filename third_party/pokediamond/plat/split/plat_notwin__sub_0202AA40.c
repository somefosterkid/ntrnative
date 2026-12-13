/* sub_0202AA40: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_0202AA40.h"

u8 sub_0202AA40(UnkStruct_sub_0202AA58 *arg0, u32 arg1)
{
    if (arg1 >= 3) {
        ErrorHandling_AssertFail();
    }
    return arg0->roamerRouteIndexes[arg1];
}

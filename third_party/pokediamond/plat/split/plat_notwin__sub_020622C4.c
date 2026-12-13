/* sub_020622C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "math_util.h"
#include "string_template.h"
#include "dpcall/BufferTypeName.h"

extern u32 sub_02062290(u32 type1, u32 type2);

s32 sub_020622C4(void *arg0, StringTemplate *messageFormat) {
    int type1;
    int type2;

    type1 = (u16)(LCRNG_Next() / 3856);
    if ((u32)type1 >= 17) {
        ErrorHandling_AssertFail();
    }
    if (type1 >= 9) {
        type1 += 1;
    }
    type2 = (u16)(LCRNG_Next() / 3856);
    if ((u32)type2 >= 17) {
        ErrorHandling_AssertFail();
    }
    if (type2 >= 9) {
        type2 += 1;
    }
    BufferTypeName(messageFormat, 0, type1);
    BufferTypeName(messageFormat, 1, type2);
    switch (sub_02062290(type1, type2)) {
    case 2:
        return 30;
    default:
    case 3:
        return 31;
    case 1:
        return 32;
    case 0:
        return 33;
    }
}

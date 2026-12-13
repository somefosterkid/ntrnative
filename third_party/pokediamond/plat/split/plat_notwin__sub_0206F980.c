/* WaitForPrinter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0206F8F4.h"

s32 sub_0201BD70(u8);

u8 WaitForPrinter(UnkStruct_sub_0206F980 *arg0) {
    if (sub_0201BD70(arg0->unk_B24) == 0) {
        return arg0->unk_B22;
    }
    return 0x14U;
}

/* ov83_02231440: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov83_02231440.h"

extern UnkStruct_ov83_02231440 ov83_0223B888;

void ov83_02231440(u32 arg0) {
    switch (arg0) {
    case 0:
        ov83_0223B888.unk_10 = 0x27;
        return;
    case 1:
        ov83_0223B888.unk_10 = 0x28;
        return;
    case 2:
        ov83_0223B888.unk_10 = 0x29;
        return;
    case 3:
        if (ov83_0223B888.unk_10 == 0x29) {
            ov83_0223B888.unk_10 = 0x2B;
            return;
        }
        ov83_0223B888.unk_10 = 0x2E;
        return;
    case 4:
        ov83_0223B888.unk_10 = 0x2F;
        /* fallthrough */
    default:
        return;
    }
}

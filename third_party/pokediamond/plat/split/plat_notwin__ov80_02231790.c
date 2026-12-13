/* ov80_02231790: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_0223113C.h"

s32 ov80_02231790(UnkStruct_ov80_02231790 *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xF, 0x20A);
    arg0->unk_2C = 0x17;
    return 3;
}

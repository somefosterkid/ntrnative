/* ov80_02233DB4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_02233DB4.h"

s32 ov80_02233DB4(UnkStruct_ov80_02233DB4 *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xF, 0x1EA);
    arg0->unk_2C = 0xF;
    return 3;
}

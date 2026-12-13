/* ov80_02236844: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02236844.h"


s32 ov80_02236844(UnkStruct_ov80_02236844 *arg0) {
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B40, 0x1A, 1, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0x12, 9);
    return 3;
}

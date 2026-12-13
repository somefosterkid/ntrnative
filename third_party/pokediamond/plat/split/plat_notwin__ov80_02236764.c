/* GTSWFCInit_AskToDisconnect: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02236488.h"


s32 GTSWFCInit_AskToDisconnect(UnkStruct_ov80_02236764 *arg0) {
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B34, 7, 1, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0xB, 0xE);
    return 3;
}

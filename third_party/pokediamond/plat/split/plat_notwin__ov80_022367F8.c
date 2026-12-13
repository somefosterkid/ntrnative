/* GTSWFCInit_ShowDisconnectingMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02236488.h"


s32 GTSWFCInit_ShowDisconnectingMessage(UnkStruct_ov80_022367F8 *arg0) {
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B40, 0x19, 1, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0xA, 0x10);
    return 3;
}

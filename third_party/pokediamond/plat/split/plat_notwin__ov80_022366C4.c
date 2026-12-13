/* GTSWFCInit_AskToSetupConnection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02236488.h"


s32 GTSWFCInit_AskToSetupConnection(UnkStruct_ov80_022366C4 *arg0) {
    GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B40, 0x10, 1, 0xF0F);
    GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0xB, 1);
    arg0->unk_100A = 1;
    return 3;
}

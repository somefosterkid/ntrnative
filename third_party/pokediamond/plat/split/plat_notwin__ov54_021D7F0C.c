/* ov54_021D7F0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"

s32 ov54_021D80BC(s32, s32);
s32 ov54_021D8C90(s32, s32, s32);

s32 ov54_021D7F0C(s32 arg0, s32 arg1) {
    CommManager_SetErrorHandling(0, 1);
    if (CommSys_CurNetId() == 0) {
        ov54_021D8C90(arg0, 2, 0);
    } else {
        ov54_021D8C90(arg0, 8, 0);
    }
    ov54_021D80BC(arg0, 3);
    return arg1;
}

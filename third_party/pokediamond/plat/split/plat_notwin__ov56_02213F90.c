/* ov56_02213F90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_system.h"

#include "../notwin/ov56_02213C08.h"

s32 ov56_02213BF4(void);

s32 ov56_02216120(void *);
s32 sub_0201BD70(u8);

s32 ov56_02213F90(UnkStruct_ov56_02213F90 *arg0, s32 arg1) {
    if (ov56_02213BF4() != 0) {
        arg0->unk_3B0 = 0x13;
    } else if (sub_0201BD70((u8) arg0->unk_178) == 0) {
        arg0->unk_3B0 = 0x13;
        ov56_02216120(arg0);
    }
    return arg1;
}

/* ov06_0223A800: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_0223A7AC.h"

s32 SysTask_CreateOnMainQueue(s32 *, void *, s32);
extern s32 ov06_0223A944;

void ov06_0223A800(UnkStruct_ov06_0223A800 *arg0) {
    arg0->unk_130 = 0;
    arg0->unk_12C = 4;
    SysTask_CreateOnMainQueue(&ov06_0223A944, arg0, 0x400);
}

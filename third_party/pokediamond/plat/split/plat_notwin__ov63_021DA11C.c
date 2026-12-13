/* ov63_021DA11C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/graphics.h"
#include "screen_fade.h"

#include "../notwin/ov63_021D93F0.h"

s32 ov63_021D88D0(void);
s32 ov63_021D8ADC(void *);

void ov63_021DA11C(UnkStruct_ov63_021DA11C *arg0) {
    ov63_021D88D0();
    ov63_021D8ADC(arg0);
    arg0->unk_298 = (s32) arg0->unk_0C;
    SetScreenColorBrightness(DS_SCREEN_MAIN, 0U);
    SetScreenColorBrightness(DS_SCREEN_SUB, 0U);
    *(s16 *)0x04000050 = 0;
    arg0->unk_28E = 1;
}

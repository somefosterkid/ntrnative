#include "global.h"

#include "error_handling.h"
#include "unk_02031B0C.h"

u32 sub_02031C30(SaveApricornBox *p, s32 param_2, u32 param_3) {
    u16 uVar2;
    s32 i;

    uVar2 = p->queuedApricorns;
    if (param_2 >= 7) {
        GF_AssertFail();
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if ((uVar2 & 7) != 0) {
            uVar2 = uVar2 >> 3;
        } else {
            p->queuedApricorns |= (u16)(((param_2 + 1) & 7) << (i * 3));
            p->queuedApricorns |= 0x8000;
            p->mixStartSteps = param_3;
            if (p->juiceServings == 0) {
                p->juiceAgingSteps = param_3;
            }
            p->mixWord &= 0xc0000000;
            ApricornBox_TakeApricorn(p, param_2, 1);
            return 1;
        }
    }
    return 0;
}

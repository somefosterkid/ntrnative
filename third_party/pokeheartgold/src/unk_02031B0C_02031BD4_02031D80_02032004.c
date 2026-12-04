#include "global.h"

#include "unk_02031B0C.h"

s32 sub_02031DA0(u8 *, ApricornJuiceRanks *);

s32 sub_02032004(void *arg0);

s32 sub_02032004(void *arg0) {
    ApricornJuiceRanks sp0;

    sub_02031DA0(arg0, &sp0);
    if (sp0.rankCount == 0) {
        return 0;
    }
    return sp0.order[0] + 1;
}

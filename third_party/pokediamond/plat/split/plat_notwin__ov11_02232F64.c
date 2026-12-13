/* ov11_02232F64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_lib.h"

s32 ov11_0223A424(s32, s32);

s32 ov11_02232F64(s32 arg0, s32 arg1) {
    if (BattleIO_QueueIsEmpty(arg1) != 0) {
        ov11_0223A424(arg1, 1);
    } else {
        BattleIO_UpdateTimeout(arg1);
    }
    return 0;
}

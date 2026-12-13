/* BtlCmd_CheckSafariGameDone: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "pc_boxes.h"

#include "../notwin/ov11_0223A3B4.h"

s32 BattleSystem_GetPartyCount(void *, s32);
s32 ov11_0223A404(s32);
s32 ov11_0223A424(s32, s32);

s32 BtlCmd_CheckSafariGameDone(UnkStruct_BtlCmd_CheckSafariGameDone *arg0, s32 arg1) {
    s32 temp_r6;

    ov11_0223A424(arg1, 1);
    temp_r6 = ov11_0223A404(arg1);
    if (((BattleSystem_GetPartyCount(arg0, 0) != 6) || (PCBoxes_FirstEmptyBox(arg0->unk_64) != 0x12)) && (arg0->unk_2410 != 0)) {
        ov11_0223A424(arg1, temp_r6);
    }
    return 0;
}

/* PartyMenu_SelectSoftboiled: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0207537C.h"

s32 PartyMenu_StartFieldMoveHPTransfer(void);

void PartyMenu_SelectSoftboiled(UnkStruct_sub_02075398 *arg0, s32 *arg1) {
    s32 temp_r0;

    temp_r0 = PartyMenu_StartFieldMoveHPTransfer();
    *arg1 = temp_r0;
    if (temp_r0 == 0x1A) {
        arg0->unk_B2E = 0xE;
    }
}

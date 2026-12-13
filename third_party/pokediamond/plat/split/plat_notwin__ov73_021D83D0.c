/* ov73_021D83D0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov73_021D7F74.h"

s32 ov73_021DA8BC(void *, u8, s32);
s32 ov73_021DAAA8(void *);
s32 ov73_021DB62C(u16, u8);
extern u32 ov73_021DBC60[];
extern u32 ov73_021DBC6C[];
BOOL PlaySE(u16 seqID);

void ov73_021D83D0(UnkStruct_ov73_021D83D0_0 *arg0) {
    u8 temp_r0;
    UnkStruct_ov73_021D83D0 *temp_r4;

    temp_r4 = &arg0->unk_14C4;
    if (temp_r4->unk_13 != 0) {
        ov73_021DA8BC(arg0->unk_670, temp_r4->unk_0D, 2);
        PlaySE((u16) ov73_021DBC60[temp_r4->unk_0D]);
    }
    temp_r0 = temp_r4->unk_12;
    if (temp_r0 == 1) {
        ov73_021DA8BC(arg0->unk_670, temp_r4->unk_0D, 1);
        PlaySE((u16) ov73_021DBC6C[temp_r4->unk_0D]);
    } else if (temp_r0 == 2) {
        ov73_021DA8BC(arg0->unk_670, temp_r4->unk_0D, 0);
    }
    if (ov73_021DB62C(temp_r4->unk_0A, temp_r4->unk_0D) == 0) {
        ov73_021DAAA8(arg0->unk_670);
    }
}

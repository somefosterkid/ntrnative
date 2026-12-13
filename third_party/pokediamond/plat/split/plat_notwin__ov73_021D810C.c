/* ov73_021D810C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay083/ov83_0223D6A8.h"
#include "overlay083/ov83_0223F7F4.h"

#include "../notwin/ov73_021D7F74.h"

s32 ov73_021D817C(s32);
s32 ov73_021D8254(s32);
s32 ov73_021D82FC(s32);
s32 ov73_021D83D0(s32);
s32 ov73_021D8458(s32);
s32 ov73_021D84FC(s32);
s32 ov73_021D85E4(s32);

void ov73_021D810C(s32 arg0) {
    UnkStruct_ov73_021D810C *temp_r4;

    temp_r4 = arg0 + 0x14C4;
    ov83_0223E4A4(arg0 + 0x5A4, temp_r4->unk_08);
    ov73_021D85E4(arg0);
    ov83_0223E4C0(arg0 + 0x5A4, ov83_0223FB68(temp_r4->unk_0A, temp_r4->unk_0D));
    ov83_0223E51C(arg0 + 0x5A4, temp_r4->unk_0D);
    ov83_0223E658(arg0 + 0x61C);
    ov73_021D817C(arg0);
    ov73_021D8458(arg0);
    ov73_021D8254(arg0);
    ov73_021D82FC(arg0);
    ov73_021D83D0(arg0);
    ov73_021D84FC(arg0);
}

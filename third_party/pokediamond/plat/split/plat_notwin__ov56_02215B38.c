/* ov56_02215B38: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field_comm_manager.h"
#include "struct_defs/wi_fi_list.h"
#include "unk_0202F1D4.h"
#include "wifi_list.h"

#include "../notwin/ov56_02214470.h"
#include "dpcall/sub_020331C4.h"

s32 sub_02031810(void);

s32 ov56_02215EA4(void *, s32, s32);
s32 sub_0201BD70(u8);

s32 ov56_02215B38(UnkStruct_ov56_02215B38 *arg0, s32 arg1) {
    if (sub_0201BD70((u8) arg0->unk_178) != 0) {
        return arg1;
    }
    if (arg0->unk_3C4 == 1) {
        arg0->unk_3C4 = 0;
        sub_020331C4();
    }
    if (sub_02031810() == 0) {
        sub_0202B0F8(arg0->unk_00);
        ov56_02215EA4(arg0, 0x1A, 1);
        arg0->unk_3B0 = 0x3B;
        arg0->unk_3C4 = 0x1E;
    }
    return arg1;
}

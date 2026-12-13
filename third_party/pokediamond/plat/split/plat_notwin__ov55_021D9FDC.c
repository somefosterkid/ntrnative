/* ov55_021D9FDC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "menu.h"

#include "../notwin/ov55_021D95EC.h"

s32 sub_0201BD70(u8);
extern WindowTemplate ov55_021DA2AC;

s32 ov55_021D9FDC(UnkStruct_ov55_021D9FDC *arg0, s32 arg1) {
    if (sub_0201BD70((u8) arg0->unk_E4) == 0) {
        arg0->unk_E8 = Menu_MakeYesNoChoice(arg0->unk_04, &ov55_021DA2AC, 0x1D9U, 0xBU, 0x34U);
        arg0->unk_3B0 = 0x1D;
    }
    return arg1;
}

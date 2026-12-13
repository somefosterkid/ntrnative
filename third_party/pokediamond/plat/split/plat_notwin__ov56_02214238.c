/* ov56_02214238: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "menu.h"
#include "nintendo_wfc/main.h"
#include "struct_defs/wi_fi_list.h"
#include "wifi_list.h"

#include "../notwin/ov56_02213C08.h"

s32 sub_0201BD70(u8);
extern WindowTemplate ov56_02216308;

s32 ov56_02214238(UnkStruct_ov56_02214238 *arg0, s32 arg1) {
    if (sub_0201BD70((u8) arg0->unk_178) == 0) {
        WiFiList_SetHostFriendCurrentDate(arg0->unk_00, NintendoWFC_GetHostFriendIdx());
        arg0->unk_17C = Menu_MakeYesNoChoice(arg0->unk_C0, &ov56_02216308, 0x1D9U, 0xBU, 0x36U);
        arg0->unk_3B0 = 0x1A;
    }
    return arg1;
}

/* ov56_022150A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_information.h"
#include "nintendo_wfc/main.h"
#include "savedata.h"

#include "../notwin/ov56_022150A4.h"

void ov56_022160E4(void *, s32);
void ov56_02215EA4(void *, s32, s32);
void ov56_0221617C(void *, s32);
void sub_020331E8(void);
void sub_020331E8(void);

s32 ov56_022150A4(UnkStruct_ov56_022150A4 *arg0, s32 arg1)
{
    u8 type = arg0->unk_04->unk_1B;
    u8 v = arg0->unk_04->unk_3F[NintendoWFC_GetHostFriendIdx()][0];

    if (type == 0xC && v == 5) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 0xD && v == 6) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 0xE && v == 7) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 9 && v == 2) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 0xA && v == 3) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 0xB && v == 4) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 0xF && v == 8) {
        arg0->unk_3B0 = 0x30;
    } else if (type == 0x10 && v == 1) {
        arg0->unk_3B0 = 0x16;
        return arg1;
    } else {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xE, 0);
        arg0->unk_3B0 = 0x1D;
        ov56_0221617C(arg0, 0x10);
        CommManager_EndWifiMatch();
        return arg1;
    }

    ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
    ov56_02215EA4(arg0, 7, 0);
    CommInfo_Init(arg0->unk_C4, 0);
    arg0->unk_3B0 = 0x30;
    arg0->unk_3C4 = 0x1E;
    return arg1;
}

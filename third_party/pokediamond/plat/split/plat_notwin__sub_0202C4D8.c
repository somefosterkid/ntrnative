/* WirelessManager_ConnectClientAuto: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0202C4D8.h"

s32 sub_0202C198(s32);
s32 WirelessManager_StartScan(void);
extern UnkStruct_sub_0202C4D8 UNK_021C59D8;

s32 WirelessManager_ConnectClientAuto(s32 arg0, UnkStruct_sub_0202C4D8_2 *arg1, s16 arg2) {
    UNK_021C59D8.unk_04->unk_1308 = 0x200;
    UNK_021C59D8.unk_04->unk_1304 = 0x40;
    sub_0202C198(2);
    UNK_021C59D8.unk_04->unk_1256 = 1;
    UNK_021C59D8.unk_04->unk_12EC = (u16) arg1->unk_04;
    UNK_021C59D8.unk_04->unk_12EA = (u16) arg1->unk_02;
    UNK_021C59D8.unk_04->unk_12E8 = (u16) arg1->unk_00;
    UNK_021C59D8.unk_04->unk_1314 = arg0;
    UNK_021C59D8.unk_04->unk_1300 = 0;
    UNK_021C59D8.unk_04->unk_130C = arg2;
    UNK_021C59D8.unk_04->unk_12E4 = 0;
    UNK_021C59D8.unk_04->unk_130E = 1;
    if (WirelessManager_StartScan() == 0) {
        sub_0202C198(9);
        return 0;
    }
    return 1;
}

/* ov82_0222E8C8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "gts_application/networking.h"
#include "wifi_battle_tower/http.h"

#include "../notwin/ov82_0222E7E8.h"

s32 ov82_0222F724(void *);

s32 ov82_0222E8C8(UnkStruct_ov82_0222E8C8 *arg0) {
    s32 temp_r0;
    u32 temp_r1;

    if (GTSNetworking_RequestComplete() != 0) {
        temp_r0 = BattleTowerHttp_GetResult();
        temp_r1 = temp_r0 + 7;
        switch (temp_r1) {
        case 6:
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            break;
        case 5:
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            break;
        case 4:
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            break;
        case 1:
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            break;
        case 0:
        case 3:
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            break;
        case 2:
            arg0->unk_EC0 = temp_r0;
            arg0->unk_1C = 0x33;
            NetworkError_DisplayGTSCriticalError();
            break;
        default:
            if (temp_r0 > 0) {
                arg0->unk_40 = temp_r0;
                arg0->unk_1C = (s32) arg0->unk_20;
            }
            break;
        }
        ov82_0222F724(arg0);
    }
    return 3;
}

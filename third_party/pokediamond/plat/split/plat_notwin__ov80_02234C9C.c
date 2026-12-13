/* GTSNetworkHandler_ReturnResponse: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "gts_application/networking.h"
#include "wifi_battle_tower/http.h"

#include "../notwin/ov80_02234BF4.h"

s32 ov80_0222DBB8(void);

s32 GTSNetworkHandler_ReturnResponse(UnkStruct_ov80_02234C9C *arg0) {
    u32 temp_r0;

    if (GTSNetworking_RequestComplete() != 0) {
        temp_r0 = ov80_0222DBB8() + 0xF;
        switch (temp_r0) {
        case 15:
            arg0->unk_2C = 0x21;
            break;
        case 10:
        case 11:
        case 12:
            CommManager_SetCommError(3);
            break;
        case 0:
        case 1:
        case 3:
        case 13:
            CommManager_SetCommError(4);
            break;
        case 2:
            NetworkError_DisplayGTSCriticalError();
            break;
        }
    }
    return 3;
}

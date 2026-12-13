/* GTSNetworkHandler_DeleteReceivedPokemonResponse: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "gts_application/networking.h"
#include "wifi_battle_tower/http.h"

#include "../notwin/ov80_022350F0.h"

s32 ov80_0222DBB8(void);

s32 GTSNetworkHandler_DeleteReceivedPokemonResponse(UnkStruct_ov80_02235168 *arg0) {
    s32 temp_r0;
    u32 temp_r1;

    if (GTSNetworking_RequestComplete() != 0) {
        temp_r0 = ov80_0222DBB8();
        temp_r1 = temp_r0 + 0xF;
        switch (temp_r1) {
        case 15:
            arg0->unk_2C = 0x21;
            break;
        case 12:
            CommManager_SetCommError(3);
            break;
        case 3:
        case 11:
            arg0->unk_3C = temp_r0;
            /* fallthrough */
        case 0:
        case 1:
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

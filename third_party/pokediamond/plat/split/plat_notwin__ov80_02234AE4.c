/* GTSNetworkHandler_WaitForPostResponse: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "gts_application/networking.h"
#include "wifi_battle_tower/http.h"

#include "../notwin/ov80_022348CC.h"

s32 ov80_0222DBB8(void);

s32 GTSNetworkHandler_MoveSelectedPokemonToGlobalTrade(void *, s32);

s32 GTSNetworkHandler_WaitForPostResponse(UnkStruct_ov80_02234AE4 *arg0) {
    s32 temp_r0;
    u32 temp_r1;

    if (GTSNetworking_RequestComplete() != 0) {
        temp_r0 = ov80_0222DBB8();
        temp_r1 = temp_r0 + 0xF;
        switch (temp_r1) {
        case 15:
            GTSNetworkHandler_MoveSelectedPokemonToGlobalTrade(arg0, 1);
            arg0->unk_2C = 0x1E;
            break;
        case 14:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x26;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x27;
            break;
        case 3:
        case 11:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x27;
            break;
        case 0:
        case 1:
        case 13:
            arg0->unk_3C = temp_r0;
            arg0->unk_2C = 0x26;
            break;
        case 2:
            NetworkError_DisplayGTSCriticalError();
            break;
        }
    }
    return 3;
}

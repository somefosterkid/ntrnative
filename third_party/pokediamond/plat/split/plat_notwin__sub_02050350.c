/* CommManUnderground_WaitForDataReadTaskClient: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "communication_information.h"
#include "underground/manager.h"

#include "../notwin/sub_02050350.h"

s32 sub_0202DCF8(void);
s32 CommManUnderground_DebugPrintDummy(s32 *);
s32 sub_02050094(s32 *, s32);
s32 CommManUnderground_MainTaskClient(void);
extern s32 UNK_02105E80;
extern UnkStruct_sub_02050350 *sFieldCommMan;
extern s32 CommManUnderground_WaitForFlagDataReceiptTaskClient;

void CommManUnderground_WaitForDataReadTaskClient(void) {
    u16 temp_r0;

    if (sFieldCommMan->unk_3C == 9) {
        CommInfo_SendPlayerInfo();
        UndergroundMan_SendPlayerState();
    }
    if (sFieldCommMan->unk_3C == 1) {
        CommPlayer_SendPosServer(0);
    }
    temp_r0 = sFieldCommMan->unk_3C;
    if (temp_r0 != 0) {
        sFieldCommMan->unk_3C = (u16) (temp_r0 - 1);
        return;
    }
    if (sub_0202DCF8() != 0) {
        CommManUnderground_DebugPrintDummy(&UNK_02105E80);
        UndergroundPlayer_SendHeldFlagOwnerInfo();
        sub_02050094(&CommManUnderground_WaitForFlagDataReceiptTaskClient, 0xC8);
        return;
    }
    CommManUnderground_MainTaskClient();
}

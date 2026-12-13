/* CommManUnderground_ConnectTaskServer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_player_manager.h"
#include "communication_system.h"
#include "underground/manager.h"
#include "underground/secret_bases.h"

#include "../notwin/sub_020501A4.h"

s32 CommManUnderground_DebugPrintDummy(s32 *);
s32 sub_02050094(s32 *, s32);
extern s32 UNK_02105E74;
extern UnkStruct_sub_0205024C *sFieldCommMan;
extern s32 CommManUnderground_MainTaskServer;

void CommManUnderground_ConnectTaskServer(void) {
    u16 temp_r0;

    UndergroundMan_Process();
    temp_r0 = sFieldCommMan->unk_3C;
    if (temp_r0 != 0) {
        sFieldCommMan->unk_3C = (u16) (temp_r0 - 1);
    }
    if ((CommSys_IsClientConnecting() != 0) || (sFieldCommMan->unk_3C == 0)) {
        if (UndergroundMan_ForceEndCurrentSysTask() != 0) {
            CommPlayerMan_ResumeFieldSystem();
        }
        CommManUnderground_DebugPrintDummy(&UNK_02105E74);
        CommPlayer_SendPos(0);
        UndergroundPlayer_SendHeldFlagOwnerInfo();
        SecretBases_SendBaseInfo();
        UndergroundMan_SendPlayerState();
        sub_02050094(&CommManUnderground_MainTaskServer, 0);
    }
}

/* CommManUnderground_MainTaskServer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "communication_system.h"
#include "underground/manager.h"
#include "underground/secret_bases.h"
#include "underground/traps.h"
#include "unk_02033200.h"

#include "../notwin/sub_020501A4.h"

void sub_020318B4(void);

s32 sub_02050094(s32 *, s32);
extern UnkStruct_sub_020502AC *sFieldCommMan;
extern s32 CommManUnderground_WaitUntilAloneTaskServer;

void CommManUnderground_MainTaskServer(void) {
    UndergroundMan_Process();
    if ((sFieldCommMan->unk_18->unk_10 == 0) && ((CommSys_CheckError() != 0) || (CommServerClient_IsClientConnecting() == 0) || ((CommSys_IsPlayerConnected(CommSys_CurNetId()) == 0) && (CommSys_IsAlone() == 0)))) {
        SecretBases_ClearBaseEntranceData(0);
        UndergroundPlayer_GetHeldFlagInfoBuffer();
        SecretBases_AbortBaseEnter();
        CommSys_SendMessage(0x2B);
        Traps_ForceEndCurrentTrapEffectClient(CommSys_CurNetId(), 1);
        UndergroundMan_ForceEndCurrentSysTask();
        sub_020318B4();
        sub_02050094(&CommManUnderground_WaitUntilAloneTaskServer, 0);
    }
}

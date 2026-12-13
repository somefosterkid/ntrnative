/* PrepCannotReceivePoketchAppMsg: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "save_player.h"
#include "savedata.h"
#include "string_template.h"

#include "../notwin/sub_02043850.h"

s32 GetCurrentPgtData(void *);

void PrepCannotReceivePoketchAppMsg(UnkStruct_sub_02043850 *arg0, s16 *arg1, s16 *arg2) {
    GetCurrentPgtData(arg0->unk_00);
    *arg1 = 0x14C;
    *arg2 = 0x13;
    StringTemplate_SetPlayerName(arg0->unk_04, 0U, SaveData_GetTrainerInfo(arg0->unk_00->unk_0C));
}

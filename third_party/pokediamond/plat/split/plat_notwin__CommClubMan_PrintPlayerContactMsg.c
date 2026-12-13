/* CommClubMan_PrintPlayerContactMsg: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "string_template.h"
#include "trainer_info.h"

#include "../notwin/ov06_0223FA60.h"

void CommClubMan_PrintPlayerContactMsg(int arg0, UnkStruct_CommClubMan_PrintPlayerContactMsg *arg1)
{
    u32 msgs[17] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    TrainerInfo *info = CommInfo_TrainerInfo(arg0);

    if (info != NULL) {
        StringTemplate_SetPlayerName(arg1->unk_58, 1, info);
    }
    CommClubMan_PrintMessage(msgs[arg1->unk_91], 1);
}

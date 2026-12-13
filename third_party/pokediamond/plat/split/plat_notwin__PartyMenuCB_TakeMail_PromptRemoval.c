/* PartyMenuCB_TakeMail_PromptRemoval: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_020741A4.h"

s32 PartyMenu_PrintLongMessage(UnkStruct_PartyMenuCB_TakeMail_PromptRemoval *, s32, s32);
s32 PartyMenuCB_TakeMail_Cancel(UnkStruct_PartyMenuCB_TakeMail_PromptRemoval *);
s32 PartyMenuCB_TakeMail_Remove(UnkStruct_PartyMenuCB_TakeMail_PromptRemoval *);

s32 PartyMenuCB_TakeMail_PromptRemoval(UnkStruct_PartyMenuCB_TakeMail_PromptRemoval *arg0) {
    PartyMenu_PrintLongMessage(arg0, 0x2F, 0);
    arg0->unk_B18 = PartyMenuCB_TakeMail_Remove;
    arg0->unk_B1C = PartyMenuCB_TakeMail_Cancel;
    arg0->unk_B22 = 0x16;
    return 0x14;
}

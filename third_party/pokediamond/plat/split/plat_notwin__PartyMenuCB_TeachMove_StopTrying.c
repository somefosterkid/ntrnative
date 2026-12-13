/* PartyMenuCB_TeachMove_StopTrying: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/sub_02076E80.h"

s32 PartyMenu_PrintLongMessage(void *, s32, s32);

s32 PartyMenuCB_TeachMove_StopTrying(UnkStruct_PartyMenuCB_TeachMove_StopTrying *arg0) {
    String *temp_r0;

    temp_r0 = MessageLoader_GetNewString(arg0->unk_69C, 0x3AU);
    StringTemplate_Format(arg0->unk_6A0, arg0->unk_6A4, temp_r0);
    String_Free(temp_r0);
    PartyMenu_PrintLongMessage(arg0, -1, 0);
    arg0->unk_5A4->unk_23 = 0;
    arg0->unk_B22 = 0x15;
    return 0x14;
}

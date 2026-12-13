/* PartyMenuCB_TeachMove_PromptStopTrying: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/sub_02076AF8.h"

extern s32 PartyMenuCB_TeachMove_StopTrying;
extern s32 PartyMenuCB_TeachMove_WantsToLearn;
String *NewString_ReadMsgData(const MessageLoader *loader, u32 entryID);
void StringExpandPlaceholders(const StringTemplate *template, String *dst, const String *fmtString);
void String_Delete(String *string);

s32 PartyMenuCB_TeachMove_PromptStopTrying(UnkStruct_sub_02076E28 *arg0) {
    String *temp_r0;

    temp_r0 = NewString_ReadMsgData(arg0->unk_69C, 0x37U);
    StringExpandPlaceholders(arg0->unk_6A0, arg0->unk_6A4, temp_r0);
    String_Delete(temp_r0);
    PartyMenu_PrintLongMessage(arg0, -1, 1);
    arg0->unk_B18 = &PartyMenuCB_TeachMove_StopTrying;
    arg0->unk_B1C = &PartyMenuCB_TeachMove_WantsToLearn;
    arg0->unk_B22 = 0x16;
    return 0x14;
}

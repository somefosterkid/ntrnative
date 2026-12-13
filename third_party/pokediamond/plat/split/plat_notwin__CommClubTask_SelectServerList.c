/* CommClubTask_SelectServerList: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_template.h"
#include "unk_02033200.h"

#include "../notwin/ov06_0223F584.h"

extern UnkStruct_CommClubMan *sCommClubMan;
extern const u8 ov06_0223F6D8[];
void sub_0202E9AC(u16 arg0, void *arg1);
void BufferPlayersName(StringTemplate *arg0, u32 idx, void *arg2);
int ov06_02240750(void);
void CommClubMan_PrintMessage(int arg0, int arg1);
void CommClubMan_SetTask(const void *arg0);

void CommClubTask_SelectServerList(void *arg0, UnkStruct_CommClubTask_SelectServerList *arg1)
{
    sub_020339AC(arg1->unk_8E, sCommClubMan->unk_7C);
    StringTemplate_SetPlayerName(arg1->unk_58, 1, sCommClubMan->unk_7C);
    if (ov06_02240750() <= 2) {
        CommClubMan_PrintMessage(1, 1);
    } else {
        CommClubMan_PrintMessage(2, 1);
    }
    CommClubMan_SetTask(ov06_0223F6D8);
}

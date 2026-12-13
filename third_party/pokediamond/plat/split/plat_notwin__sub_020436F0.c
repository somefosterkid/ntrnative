/* PrepCannotReceivedOaksLetterMsg: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "savedata.h"
#include "string_template.h"

#include "../notwin/sub_020436F0.h"

Bag *Save_Bag_Get(SaveData *saveData);

s32 GetCurrentPgtData(void *);

void PrepCannotReceivedOaksLetterMsg(UnkStruct_sub_020436F0 *arg0, s16 *arg1, s16 *arg2) {
    Save_Bag_Get(arg0->unk_00->unk_0C);
    GetCurrentPgtData(arg0->unk_00);
    *arg1 = 0x14C;
    *arg2 = 5;
    StringTemplate_SetItemName(arg0->unk_04, 0U, 0x1C4U);
}

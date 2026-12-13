/* ov06_0223F95C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_022404D8.h"
#include "error_handling.h"
#include "inlines.h"

#include "../notwin/ov06_0223F95C.h"

extern const CommClubMsgTable ov06_0224F514;
extern CommClubManager *sCommClubMan;
void CommClubMan_PrintMessage(int param0, BOOL param1);
int sub_0202DF28(void);

void ov06_0223F95C(void)
{
    CommClubMsgTable msgs = ov06_0224F514;

    if (sCommClubMan->commType >= 17) {
        ErrorHandling_AssertFail();
    }

    if (sCommClubMan->commType == 8) {
        if (sub_0202DF28() > 1) {
            CommClubMan_PrintMessage(sCommClubMan->unk_92 + 0x5E, 0);
        } else {
            CommClubMan_PrintMessage(sCommClubMan->unk_92 + 0x54, 0);
        }
        return;
    }

    CommClubMan_PrintMessage(msgs.msg[sCommClubMan->commType], 0);
}

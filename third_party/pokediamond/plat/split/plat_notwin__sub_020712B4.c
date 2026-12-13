/* sub_020712B4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"

#include "../notwin/sub_02071280.h"

u8 sub_020712B4(PartyMenuApplication *application, UnkStruct_sub_020712B4 *param1) {
    if (((u32) (application->partyMembers[application->unk_B0D].level << 0x10) >> 0x1F) == 1) {
        param1->unk_00 = 0xD;
        param1->unk_01 = 1;
        param1->unk_02 = 9;
        return 3U;
    }
    param1->unk_00 = 1;
    param1->unk_01 = 9;
    return 2U;
}

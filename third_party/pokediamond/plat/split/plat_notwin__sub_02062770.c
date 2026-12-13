/* RankingsMachine_HandleRecordsListInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "list_menu.h"
#include "system.h"

#include "../notwin/sub_02062770.h"

s32 RankingsMachine_RemoveRecordsList(void *);

s32 RankingsMachine_HandleRecordsListInput(UnkStruct_sub_02062770 *arg0) {
    u32 temp_r0;

    temp_r0 = ListMenu_ProcessInput(arg0->unk_C0);
    if (2 & gSystem.pressedKeys) {
        RankingsMachine_RemoveRecordsList(arg0);
        return 0xA;
    }
    if (!(gSystem.pressedKeys & 1)) {
        return 3;
    }
    if ((temp_r0 == -2U) || (temp_r0 == -1U) || (temp_r0 == 0xFFFF)) {
        RankingsMachine_RemoveRecordsList(arg0);
        return 0xA;
    }
    arg0->unk_1F = (s8) temp_r0;
    arg0->unk_28 = 0;
    RankingsMachine_RemoveRecordsList(arg0);
    return 4;
}

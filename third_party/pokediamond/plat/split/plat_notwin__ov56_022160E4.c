/* ov56_022160E4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "string_template.h"
#include "struct_defs/wi_fi_list.h"
#include "trainer_info.h"
#include "wifi_list.h"

#include "../notwin/ov56_02215EA4.h"

void ov56_022160E4(UnkStruct_ov56_022160E4 *arg0, s32 arg1) {
    TrainerInfo *temp_r4;

    if (arg1 != -1) {
        temp_r4 = TrainerInfo_New(HEAP_ID_54);
        TrainerInfo_SetName(temp_r4, sub_0202AEF0(arg0->unk_00, arg1));
        StringTemplate_SetPlayerName(arg0->unk_C8, 0U, temp_r4);
        Heap_Free(temp_r4);
    }
}

/* UndergroundTextPrinter_SetPlayerNameIndex1: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_template.h"
#include "trainer_info.h"

#include "../notwin/ov18_0224DD10.h"

void UndergroundTextPrinter_SetPlayerNameIndex1(UnkStruct_ov18_0224DDA0 *arg0, TrainerInfo *arg1) {
    StringTemplate_SetPlayerName(arg0->unk_28, 1U, arg1);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}

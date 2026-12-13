/* UndergroundTextPrinter_SetUndergroundAnswerWithIndex: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/moves.h"
#include "string_template.h"

#include "../notwin/ov18_0224DD10.h"
#include "dpcall/BufferInterviewAnswer.h"

void UndergroundTextPrinter_SetUndergroundAnswerWithIndex(UnkStruct_ov18_0224DE30 *arg0, u32 arg1, enum Move arg2) {
    BufferInterviewAnswer(arg0->unk_28, arg1, arg2);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}

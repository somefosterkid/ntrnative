/* UndergroundTextPrinter_SetUndergroundTrapNameWithArticle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_template.h"

#include "../notwin/ov18_0224DD10.h"
#include "dpcall/BufferUndergroundTrapNameWithArticle.h"

void UndergroundTextPrinter_SetUndergroundTrapNameWithArticle(UnkStruct_ov18_0224DF40 *arg0, u32 arg1, u32 arg2) {
    BufferUndergroundTrapNameWithArticle(arg0->unk_28, arg1, arg2);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}

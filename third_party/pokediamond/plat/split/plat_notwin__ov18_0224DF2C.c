/* UndergroundTextPrinter_SetUndergroundItemNameWithArticleWithIndex: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/moves.h"
#include "string_template.h"

#include "../notwin/ov18_0224DD10.h"
#include "dpcall/BufferUndergroundItemNameWithArticle.h"

void UndergroundTextPrinter_SetUndergroundItemNameWithArticleWithIndex(UnkStruct_ov18_0224DF2C *arg0, u32 arg1, enum Move arg2) {
    BufferUndergroundItemNameWithArticle(arg0->unk_28, arg1, arg2);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}

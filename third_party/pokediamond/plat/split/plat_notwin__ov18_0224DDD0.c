/* UndergroundTextPrinter_SetUndergroundItemNameWithArticle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/moves.h"
#include "string_template.h"

#include "../notwin/ov18_0224DD10.h"
#include "dpcall/BufferUndergroundItemNameWithArticle.h"

void UndergroundTextPrinter_SetUndergroundItemNameWithArticle(UnkStruct_ov18_0224DDD0 *arg0, enum Move arg1) {
    BufferUndergroundItemNameWithArticle(arg0->unk_28, 2U, arg1);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}

/* SetupEntriesCount: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/string.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov83_02231AA0.h"

s32 SetupEntriesCount(UnkStruct_ov83_02231D9C *arg0) {
    StringTemplate_SetNumber(arg0->unk_29A0, 0U, 0, 1U, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    return 1;
}

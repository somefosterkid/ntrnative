/* UndergroundTextPrinter_GetString: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov18_0224DBE4.h"

String *UndergroundTextPrinter_GetString(UnkStruct_ov18_0224DBE4 *arg0) {
    String *var_r2;

    var_r2 = arg0->unk_00;
    if (((s32) (arg0->unk_40 << 0x1E) >> 0x1F) != 0) {
        StringTemplate_Format(arg0->unk_28, arg0->unk_04, var_r2);
        var_r2 = arg0->unk_04;
        arg0->unk_40 = (s32) (arg0->unk_40 & ~2);
    }
    return var_r2;
}

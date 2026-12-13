/* ov82_0222EAA4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/string.h"
#include "nitro/mi/memory.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov82_0222E7E8.h"

s32 ov82_0222DF6C(void *, s32, s32);
s32 ov82_0222F4D8(void *, s32, s32, s32, s32);
void BufferIntegerAsString(StringTemplate *template, u32 idx, int num, u32 maxDigits, enum PaddingMode paddingMode, enum CharsetMode charsetMode);

s32 ov82_0222EAA4(UnkStruct_ov82_0222EAA4 *arg0) {
    BufferIntegerAsString(arg0->unk_B78, 0U, arg0->unk_44, 3U, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    BufferIntegerAsString(arg0->unk_B78, 1U, arg0->unk_3C, 2U, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    ov82_0222F4D8(arg0, arg0->unk_B7C, 1, 1, 0xF0F);
    ov82_0222DF6C(arg0, 0x2D, 0xF);
    MIi_CpuClearFast(0U, arg0->unk_48, 0xA38U);
    return 3;
}

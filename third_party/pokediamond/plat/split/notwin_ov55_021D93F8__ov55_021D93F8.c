/* ov55_021D93F8: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"
#include <nitro.h>

#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021D93F8(UnkStruct_ov55_021D868C *param0, u64 friendCode)
{
    StringTemplate_SetNumber(param0->strTemplate, 1, friendCode / 100000000, 4, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_SetNumber(param0->strTemplate, 2, (friendCode / 10000) % 10000, 4, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_SetNumber(param0->strTemplate, 3, friendCode % 10000, 4, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
}

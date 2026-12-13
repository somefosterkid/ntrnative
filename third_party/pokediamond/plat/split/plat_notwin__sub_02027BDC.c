/* sub_02027BDC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "inlines.h"
#include "struct_defs/photo_accessory.h"
#include "struct_defs/struct_02029C88.h"

u8 sub_02027CF8(const PhotoAccessory *accessory);

static inline BOOL inline_02029CD0(const UnkStruct_02029C88 *param0)
{
    u32 value = param0->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

u8 sub_02027BDC(const UnkStruct_02029C88 *param0, int param1)
{
    GF_ASSERT(param1 < (21 - 1));
    GF_ASSERT(param0->unk_40 & (1 << param1));
    GF_ASSERT(inline_02029CD0(param0));
    return sub_02027CF8(&param0->accessories[param1]);
}

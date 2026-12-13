/* sub_020277B4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "inlines.h"
#include "nnsys/g2d/fmt/g2d_Vec_data.h"
#include "overlay022/struct_ov22_02255040.h"
#include "software_sprite.h"
#include "struct_defs/photo_accessory.h"
#include "struct_defs/struct_02029C88.h"

void PhotoAccessory_SetData(PhotoAccessory *accessory, u8 param1, u8 xPos, u8 yPos, u8 priority);

static inline BOOL inline_02029CD0(const UnkStruct_02029C88 *param0)
{
    u32 value = param0->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

void sub_020277B4(UnkStruct_02029C88 *param0, const UnkStruct_ov22_02255040 *param1, int param2)
{
    NNSG2dSVec2 v0 = SoftwareSprite_GetPosition(param1->unk_04);
    int v1 = SoftwareSprite_GetPriority(param1->unk_04);

    GF_ASSERT(param2 < (21 - 1));
    GF_ASSERT(v0.x < 256);
    GF_ASSERT(v0.y < 256);
    GF_ASSERT(v1 > -128);
    GF_ASSERT(!(param0->unk_40 & (1 << param2)));
    GF_ASSERT(inline_02029CD0(param0));

    PhotoAccessory_SetData(&param0->accessories[param2], param1->unk_00, v0.x, v0.y, v1);
    param0->unk_40 |= 1 << param2;
}

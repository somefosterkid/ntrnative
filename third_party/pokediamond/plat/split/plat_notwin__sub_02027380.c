/* sub_02027380: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "inlines.h"
#include "nnsys/g2d/fmt/g2d_Vec_data.h"
#include "overlay022/struct_ov22_02255040.h"
#include "software_sprite.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/photo_accessory.h"

void PhotoAccessory_SetData(PhotoAccessory *accessory, u8 param1, u8 xPos, u8 yPos, u8 priority);

static inline BOOL DressUpPhoto_IsValid(const DressUpPhoto *photo)
{
    u32 value = photo->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

void sub_02027380(DressUpPhoto *photo, const UnkStruct_ov22_02255040 *param1, int param2)
{
    NNSG2dSVec2 v0 = SoftwareSprite_GetPosition(param1->unk_04);
    int v1 = SoftwareSprite_GetPriority(param1->unk_04);

    GF_ASSERT(param2 < (11 - 1));
    GF_ASSERT(v0.x < 256);
    GF_ASSERT(v0.y < 256);
    GF_ASSERT(v1 > -128);
    GF_ASSERT(!(photo->unk_3C & (1 << param2)));
    GF_ASSERT(DressUpPhoto_IsValid(photo));

    PhotoAccessory_SetData(&photo->accessories[param2], param1->unk_00, v0.x, v0.y, v1);
    photo->unk_3C |= 1 << param2;
}

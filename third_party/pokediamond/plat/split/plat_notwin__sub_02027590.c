/* sub_02027590: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/photo_accessory.h"

static inline BOOL DressUpPhoto_IsValid(const DressUpPhoto *photo)
{
    u32 value = photo->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

const PhotoAccessory *sub_02027590(const DressUpPhoto *photo, int param1)
{
    GF_ASSERT(param1 < (11 - 1));
    GF_ASSERT(photo->unk_3C & (1 << param1));
    GF_ASSERT(DressUpPhoto_IsValid(photo));
    return &photo->accessories[param1];
}

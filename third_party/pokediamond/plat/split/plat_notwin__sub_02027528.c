/* sub_02027528: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "struct_defs/dress_up_photo.h"

static inline BOOL DressUpPhoto_IsValid(const DressUpPhoto *photo)
{
    u32 value = photo->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

BOOL sub_02027528(const DressUpPhoto *photo, int param1)
{
    GF_ASSERT(param1 < (11 - 1));
    GF_ASSERT(DressUpPhoto_IsValid(photo));
    return photo->unk_3C & (1 << param1);
}

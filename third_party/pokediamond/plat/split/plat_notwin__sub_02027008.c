/* sub_02027008: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "struct_defs/dress_up_photo.h"
#include "struct_defs/image_clips.h"

static inline BOOL DressUpPhoto_IsValid(const DressUpPhoto *photo)
{
    u32 value = photo->integrity;

    if (value == 0x1234 || value == 0x2345) {
        return TRUE;
    }

    return FALSE;
}

DressUpPhoto *sub_02027008(ImageClips *imageClips, int slot)
{
    GF_ASSERT(slot < SAVED_PHOTOS_COUNT);
    GF_ASSERT(DressUpPhoto_IsValid(&imageClips->savedPhotos[slot]));
    return &imageClips->savedPhotos[slot];
}

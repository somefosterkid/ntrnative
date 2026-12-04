#include "global.h"

#include "error_handling.h"
#include "dress_up_photo.h"
#include "unk_0202B614.h"

s32 sub_0202B614(s32);

u8 sub_0202BE80(const DressUpPhoto *photo) {
    if (sub_0202B614(photo->integrity) == 0) {
        GF_AssertFail();
    }
    return photo->unk_70;
}

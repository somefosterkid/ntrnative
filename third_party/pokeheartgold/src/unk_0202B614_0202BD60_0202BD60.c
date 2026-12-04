#include "global.h"

#include "error_handling.h"
#include "dress_up_photo.h"
#include "unk_0202B614.h"

s32 sub_0202B614(s32);

void sub_0202BD60(DressUpPhoto *photo, s8 arg1) {
    if (sub_0202B614(photo->integrity) == 0) {
        GF_AssertFail();
    }
    photo->unk_70 = arg1;
}

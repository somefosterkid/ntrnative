#include "global.h"

#include "error_handling.h"
#include "dress_up_photo.h"
#include "pm_string.h"
#include "unk_0202B614.h"

s32 sub_0202B614(u32);

void sub_0202BECC(const PhotoPokemon *, String *);

void sub_0202BE60(const DressUpPhoto *photo, String *name) {
    s32 iVar1;

    iVar1 = sub_0202B614(photo->integrity);
    if (iVar1 == 0) {
        GF_AssertFail();
    }
    sub_0202BECC(&photo->photoMon, name);
    return;
}

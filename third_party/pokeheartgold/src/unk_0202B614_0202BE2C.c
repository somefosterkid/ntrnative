#include "global.h"

#include "dress_up_photo.h"

#include "pokemon_types_def.h"

BOOL sub_0202B614(u32 value);
static inline BOOL DressUpPhoto_IsValid(const DressUpPhoto *photo) {
    return sub_0202B614(photo->integrity);
}

const PhotoAccessory *sub_0202BE2C(const DressUpPhoto *photo, int param1);

const PhotoAccessory *sub_0202BE2C(const DressUpPhoto *photo, int param1) {
    ((param1 < (11 - 1)) ? (void)0 : GF_AssertFail());
    ((photo->unk_3C & (1 << param1)) ? (void)0 : GF_AssertFail());
    ((DressUpPhoto_IsValid(photo)) ? (void)0 : GF_AssertFail());

    return &photo->accessories[param1];
}

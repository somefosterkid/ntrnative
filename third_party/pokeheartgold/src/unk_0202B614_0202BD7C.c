#include "global.h"

#include "dress_up_photo.h"

#include "mail_message.h"
#include "pokemon_types_def.h"

BOOL sub_0202B614(u32 value);
static inline BOOL DressUpPhoto_IsValid(const DressUpPhoto *photo) {
    return sub_0202B614(photo->integrity);
}

void sub_0202BD7C(DressUpPhoto *photo, u16 word);
void sub_0202BDA8(DressUpPhoto *dest, const DressUpPhoto *src);

void sub_0202BD7C(DressUpPhoto *photo, u16 word) {
    ((DressUpPhoto_IsValid(photo)) ? (void)0 : GF_AssertFail());

    MailMsg_Init(&photo->title);
    MailMsg_SetFieldI(&photo->title, 0, word);
}

void sub_0202BDA8(DressUpPhoto *dest, const DressUpPhoto *src) {
    ((DressUpPhoto_IsValid(dest)) ? (void)0 : GF_AssertFail());
    memcpy(dest, src, sizeof(DressUpPhoto));
}

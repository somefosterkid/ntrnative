#include "global.h"

#include "overlay_109_photo_album_app.h"

void ov109_021E7178(PhotoAlbumApp *app, Photo *photo, u16 arg2, s32 arg3, u8 arg4) {
    u8 v1;

    v1 = 0;
    if (photo != NULL) {
        v1 = photo->iconId + 1;
    }
    ov109_021E7114(app, v1, arg2, (u8)(((u32)(arg3 << 0x17) >> 0x18) + ((6 * arg3) + 4)), (u8)((arg4 * 5) + 1));
}


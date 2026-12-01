#include "global.h"

#include "sprite.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"

extern UnkStruct_ov97_0223F434 *ov74_0223D338;

void ov74_02231FB0(void);

void ov74_02231FB0(void) {
    s32 v0;
    UnkStruct_ov97_0223F434 *v1;

    v1 = ov74_0223D338;
    v0 = 0;
    do {
        if (v1->iconSprite != NULL) {
            DC_FlushRange(v1->unk_0C, 0x200U);
            GX_LoadOBJ(v1->unk_0C, v1->unk_00, 0x200U);
            Sprite_SetPaletteOverride(v1->iconSprite, v1->unk_04);
        }
        v0 += 1;
        v1 += 1;
    } while (v0 < 0x1E);
}

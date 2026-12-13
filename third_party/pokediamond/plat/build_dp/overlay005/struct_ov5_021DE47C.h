// D/P layout layer (METHOD.md "D/P layout layer"): Platinum's overlay005/struct_ov5_021DE47C.h with the D/P sprite collection.
// D/P vs Platinum (ov05_021E3E64 reads the four SpriteResourceCollection pointers at +0x12C..+0x138; the whole object is 0x13C):
// the renderer between unk_00 and the resource collections is 0x128 bytes in D/P (G2dRenderer is 0x18C in Platinum).
#ifndef POKEPLATINUM_STRUCT_OV5_021DE47C_H
#define POKEPLATINUM_STRUCT_OV5_021DE47C_H

#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"

typedef struct {
    SpriteList *unk_00;
    u8 unk_04[0x128];
    SpriteResourceCollection *unk_12C[4];
} UnkStruct_ov5_021DE47C;

typedef char LAYER_CHK_UnkStruct_ov5_021DE47C[(sizeof(UnkStruct_ov5_021DE47C) == 0x13C) ? 1 : -1];   /* D/P size (32-bit) */

#endif // POKEPLATINUM_STRUCT_OV5_021DE47C_H

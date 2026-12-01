#include "global.h"

#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_021_ef610.h"

extern s32 ov96_0221BAE8;

void ov96_021EFA04(UnkStruct_ov96_021EF610 *arg0);

void ov96_021EFA04(UnkStruct_ov96_021EF610 *arg0) {
    ManagedSprite_SetAnim(arg0->sprites[2], *(arg0->unk_21 + (&ov96_0221BAE8 + arg0->unk_20 * 2)));
}

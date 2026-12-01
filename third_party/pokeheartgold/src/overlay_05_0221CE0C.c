#include "global.h"

#include "sprite_system.h"
#include "overlay_05.h"
#include "overlay_05_unk_struct_ov10_0221_fb28_t.h"
#include "sprite.h"

void ov05_0221CE0C(UnkStruct_ov10_0221FB28 *arg0);

void ov05_0221CE0C(UnkStruct_ov10_0221FB28 *arg0) {
    u32 i;

    for (i = 0; i < arg0->unk_210; i++) {
        Sprite_DeleteAndFreeResources(arg0->unk_198[i]);
    }
    SpriteSystem_FreeResourcesAndManager(arg0->unk_190, arg0->unk_194);
    SpriteSystem_Free(arg0->unk_190);
}

void ov05_0221CE50(UnkStruct_ov10_0221FB28 *arg0) {
    u16 i;

    for (i = 0; i < arg0->unk_210; i++) {
        Sprite_UpdateAnim(arg0->unk_198[i]->sprite, FX32_CONST(1));
    }
}

/* ov56_022127D4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gx_layers.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"

#include "../notwin/ov56_0221269C.h"

void ov56_022127D4(UnkStruct_ov56_022127D4 *arg0) {
    AffineSpriteListTemplate template;
    int i;

    SpriteResourcesHeader_Init(&arg0->unk_2E0, 0, 0, 0, 0, -1, -1, 0, 0, arg0->unk_2B0[0], arg0->unk_2B0[1], arg0->unk_2B0[2], arg0->unk_2B0[3], NULL, NULL);
    template.list = arg0->unk_184;
    template.resourceData = &arg0->unk_2E0;
    template.position.z = 0;
    template.affineScale.x = 0x1000;
    template.affineScale.y = 0x1000;
    template.affineScale.z = 0x1000;
    template.affineZRotation = 0;
    template.priority = 1;
    template.vramType = 1;
    template.heapID = 0x36;
    for (i = 0; i < 5; i++) {
        template.position.x = 0x18000;
        template.position.y = ((i * 32 + 32) << 12) + (256 << 12);
        arg0->unk_328[i] = SpriteList_AddAffine(&template);
        Sprite_SetAnimateFlag(arg0->unk_328[i], 1);
        Sprite_SetAnim(arg0->unk_328[i], i);
        Sprite_SetExplicitPriority(arg0->unk_328[i], 2);
        Sprite_SetDrawFlag(arg0->unk_328[i], 0);
    }
    GXLayers_EngineAToggleLayers(0x10, 1);
}

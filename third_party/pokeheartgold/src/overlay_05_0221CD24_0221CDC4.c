#include "global.h"

#include "overlay_05.h"
#include "sprite_system.h"
#include "overlay_05_unk_struct_ov10_0221_fb28_t.h"

ManagedSprite *ov05_0221CDC4(UnkStruct_ov10_0221FB28 *arg0, const u32 *arg1) {
    ManagedSpriteTemplate unkTemplate;

    unkTemplate.x = 0;
    unkTemplate.y = 0;
    unkTemplate.z = 0;
    unkTemplate.animation = 0;
    unkTemplate.drawPriority = arg1[5];
    unkTemplate.pal = arg1[6];
    unkTemplate.vram = NNS_G2D_VRAM_TYPE_2DMAIN;
    unkTemplate.resIdList[0] = arg1[0];
    unkTemplate.resIdList[1] = arg1[1];
    unkTemplate.resIdList[2] = arg1[2];
    unkTemplate.resIdList[3] = arg1[3];
    unkTemplate.bgPriority = arg1[4];
    unkTemplate.vramTransfer = 0;
    return SpriteSystem_NewSprite(arg0->unk_190, arg0->unk_194, &unkTemplate);
}

#include "global.h"

#include "overlay_98.h"
#include "sprite_system.h"

void ov98_0221E784(SpriteSystem *spriteSystem, SpriteManager *spriteManager, const s32 *resIds, s32 vram) {
    SpriteSystem_LoadCharResObj(spriteSystem, spriteManager, NARC_a_0_0_8, 0x4C, 0, vram, resIds[0]);
    SpriteSystem_LoadPlttResObj(spriteSystem, spriteManager, NARC_a_0_0_8, 0x4B, 0, 1, vram, resIds[1]);
    SpriteSystem_LoadCellResObj(spriteSystem, spriteManager, NARC_a_0_0_8, 0x4D, 0, resIds[2]);
    SpriteSystem_LoadAnimResObj(spriteSystem, spriteManager, NARC_a_0_0_8, 0x4E, 0, resIds[3]);
}

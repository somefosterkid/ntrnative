/* EggHatch_CreateSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "nitro/hw/common/lcd.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_system.h"

void EggHatch_CreateSprites(EggHatchCutscene *eggHatch)
{
    SpriteTemplate spriteTemplate;

    spriteTemplate.x = 128;
    spriteTemplate.y = 120;
    spriteTemplate.z = 0;
    spriteTemplate.animIdx = 0;
    spriteTemplate.priority = 0;
    spriteTemplate.plttIdx = 0;
    spriteTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteTemplate.bgPriority = 2;
    spriteTemplate.vramTransfer = FALSE;

    spriteTemplate.resources[SPRITE_RESOURCE_CHAR] = 20000;
    spriteTemplate.resources[SPRITE_RESOURCE_PLTT] = 20001;
    spriteTemplate.resources[SPRITE_RESOURCE_CELL] = 20002;
    spriteTemplate.resources[SPRITE_RESOURCE_ANIM] = 20003;
    spriteTemplate.resources[SPRITE_RESOURCE_MULTI_CELL] = SPRITE_RESOURCE_NONE;
    spriteTemplate.resources[SPRITE_RESOURCE_MULTI_ANIM] = SPRITE_RESOURCE_NONE;

    eggHatch->eggSprite = SpriteSystem_NewSprite(eggHatch->graphics.spriteSys, eggHatch->graphics.spriteMan, &spriteTemplate);

    ManagedSprite_TickFrame(eggHatch->eggSprite);
    ManagedSprite_SetAffineOverwriteMode(eggHatch->eggSprite, AFFINE_OVERWRITE_MODE_DOUBLE);

    spriteTemplate.x = 0;
    spriteTemplate.y = -16;
    spriteTemplate.bgPriority = 0;
    spriteTemplate.resources[SPRITE_RESOURCE_CHAR] = 25000;
    spriteTemplate.resources[SPRITE_RESOURCE_PLTT] = 25001;
    spriteTemplate.resources[SPRITE_RESOURCE_CELL] = 25002;
    spriteTemplate.resources[SPRITE_RESOURCE_ANIM] = 25003;

    eggHatch->topBarSprite = SpriteSystem_NewSprite(eggHatch->graphics.spriteSys, eggHatch->graphics.spriteMan, &spriteTemplate);
    ManagedSprite_TickFrame(eggHatch->topBarSprite);

    spriteTemplate.y = HW_LCD_HEIGHT - 48;

    eggHatch->bottomBarSprite = SpriteSystem_NewSprite(eggHatch->graphics.spriteSys, eggHatch->graphics.spriteMan, &spriteTemplate);
    ManagedSprite_TickFrame(eggHatch->bottomBarSprite);
}

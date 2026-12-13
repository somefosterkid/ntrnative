#include "applications/capsule_menu/graphics.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "struct_defs/seal_case.h"

#include "applications/capsule_menu/defs.h"
#include "applications/capsule_menu/main.h"
#include "applications/capsule_menu/manager.h"

#include "ball_seal_info.h"
#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "text.h"

#define SEAL_COUNT_TEXT_XOFFSET 7

void CapsuleGraphics_InitCapsuleSprites(CapsuleAppManager *appMan)
{
    CapsuleGraphics_LoadCapsuleSprites(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, appMan->graphicsMan.paletteData, 266, 286, 174, 82, NNS_G2D_VRAM_TYPE_2DMAIN, 2, 1);
    CapsuleGraphics_LoadCapsuleSprites(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, appMan->graphicsMan.paletteData, 275, 291, 179, 87, NNS_G2D_VRAM_TYPE_2DMAIN, 2, 1);
    SpriteTemplate spriteTemplate;

    for (int i = 0; i < CAPSULE_NUM; i++) {
        spriteTemplate.x = 0;
        spriteTemplate.y = 0;
        spriteTemplate.z = 0;
        spriteTemplate.animIdx = appMan->capsuleSprites[i].animIdx;
        spriteTemplate.priority = 40 - i;
        spriteTemplate.plttIdx = 0;
        spriteTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
        spriteTemplate.bgPriority = 2;
        spriteTemplate.vramTransfer = FALSE;
        spriteTemplate.resources[0] = 11266;
        spriteTemplate.resources[1] = 11286;
        spriteTemplate.resources[2] = 11174;
        spriteTemplate.resources[3] = 11082;
        spriteTemplate.resources[4] = SPRITE_RESOURCE_NONE;
        spriteTemplate.resources[5] = SPRITE_RESOURCE_NONE;

        appMan->capsuleSprites[i].sprite = SpriteSystem_NewSprite(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, &spriteTemplate);
        s16 x, y;

        CapsuleGraphics_GetCapsuleGridLocation(i, &x, &y);
        ManagedSprite_SetPositionXY(appMan->capsuleSprites[i].sprite, x, y);
    }

    spriteTemplate.x = 0;
    spriteTemplate.y = 0;
    spriteTemplate.z = 0;
    spriteTemplate.animIdx = 0;
    spriteTemplate.priority = 20;
    spriteTemplate.plttIdx = 0;
    spriteTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteTemplate.bgPriority = 2;
    spriteTemplate.vramTransfer = FALSE;
    spriteTemplate.resources[0] = 11275;
    spriteTemplate.resources[1] = 11291;
    spriteTemplate.resources[2] = 11179;
    spriteTemplate.resources[3] = 11087;
    spriteTemplate.resources[4] = SPRITE_RESOURCE_NONE;
    spriteTemplate.resources[5] = SPRITE_RESOURCE_NONE;

    appMan->cursor[0] = SpriteSystem_NewSprite(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, &spriteTemplate);
    appMan->cursor[1] = SpriteSystem_NewSprite(appMan->graphicsMan.spriteSystem, appMan->graphicsMan.spriteManager, &spriteTemplate);

    s16 x, y;

    CapsuleGraphics_GetCapsuleGridLocation(*appMan->capsuleIndex, &x, &y);
    ManagedSprite_SetPositionXY(appMan->cursor[0], x, y);
    ManagedSprite_SetPositionXY(appMan->cursor[1], x, y);
    ManagedSprite_SetPriority(appMan->cursor[1], 25);
    ManagedSprite_SetAnim(appMan->cursor[0], 0);
    ManagedSprite_SetAnim(appMan->cursor[1], 0);
}

void CapsuleGraphics_LoadCapsuleUI(CapsuleAppManager *appMan);

#include "applications/poffin_case/sprites.h"

#include <nitro.h>

#include "communication_system.h"
#include "gx_layers.h"
#include "network_icon.h"
#include "poffin_sprite.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_system.h"
#include "vram_transfer.h"

void PoffinManager_InitSpriteSystem(PoffinManager *param0);
void PoffinManager_FreeSpriteSystem(PoffinManager *param0);
void PoffinManager_UpdateSprites(PoffinManager *param0);

void PoffinManager_InitSpriteSystem(PoffinManager *app);

void PoffinManager_FreeSpriteSystem(PoffinManager *app)
{
    PoffinSpriteManager_Free(app->poffinSpriteMan);
    SpriteSystem_DestroySpriteManager(app->spriteSys, app->spriteMan);
    SpriteSystem_Free(app->spriteSys);
    VramTransfer_Free();
}

void PoffinManager_UpdateSprites(PoffinManager *app)
{
    SpriteSystem_DrawSprites(app->spriteMan);
    PoffinSpriteManager_DrawSprites(app->poffinSpriteMan);
}

void PoffinCaseApp_UpdateListSprites(PoffinManager *app, BOOL actionMenuOpen)
{
    if (!actionMenuOpen) {
        Sprite_SetExplicitPalette(app->listSprites[LIST_SPRITE_SELECT_BOX], 0);
        Sprite_SetAnimateFlag(app->listSprites[1], TRUE);
        Sprite_SetAnimateFlag(app->listSprites[2], TRUE);
    } else {
        Sprite_SetExplicitPalette(app->listSprites[LIST_SPRITE_SELECT_BOX], 9);
        Sprite_SetAnimateFlag(app->listSprites[1], FALSE);
        Sprite_SetAnimateFlag(app->listSprites[2], FALSE);
    }
}

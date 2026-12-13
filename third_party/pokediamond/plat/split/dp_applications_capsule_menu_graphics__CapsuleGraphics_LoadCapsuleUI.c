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

void CapsuleGraphics_InitCapsuleSprites(CapsuleAppManager *appMan);

void CapsuleGraphics_LoadCapsuleUI(CapsuleAppManager *appMan)
{
    SpriteSystem *spriteSystem = appMan->graphicsMan.spriteSystem;
    SpriteManager *spriteManager = appMan->graphicsMan.spriteManager;
    PaletteData *paletteData = appMan->graphicsMan.paletteData;
    enum NarcID narcID = NARC_INDEX_APPLICATION__CUSTOM_BALL__DATA__CB_DATA;

    SpriteSystem_LoadPaletteBuffer(paletteData, PLTTBUF_SUB_OBJ, spriteSystem, spriteManager, narcID, 290, FALSE, 3, NNS_G2D_VRAM_TYPE_2DSUB, 26290);
    SpriteSystem_LoadCharResObj(spriteSystem, spriteManager, narcID, 273, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, 25273);
    SpriteSystem_LoadCellResObj(spriteSystem, spriteManager, narcID, 177, TRUE, 27177);
    SpriteSystem_LoadAnimResObj(spriteSystem, spriteManager, narcID, 85, TRUE, 28085);
    SpriteSystem_LoadCharResObj(spriteSystem, spriteManager, narcID, 274, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, 25274);
    SpriteSystem_LoadCellResObj(spriteSystem, spriteManager, narcID, 178, TRUE, 27178);
    SpriteSystem_LoadAnimResObj(spriteSystem, spriteManager, narcID, 86, TRUE, 28086);
    SpriteSystem_LoadCharResObj(spriteSystem, spriteManager, narcID, 270, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, 25270);
    SpriteSystem_LoadCellResObj(spriteSystem, spriteManager, narcID, 175, TRUE, 27175);
    SpriteSystem_LoadAnimResObj(spriteSystem, spriteManager, narcID, 83, TRUE, 28083);
    SpriteSystem_LoadCharResObj(spriteSystem, spriteManager, narcID, 272, TRUE, NNS_G2D_VRAM_TYPE_2DSUB, 35272);
    SpriteSystem_LoadCellResObj(spriteSystem, spriteManager, narcID, 176, TRUE, 27176);
    SpriteSystem_LoadAnimResObj(spriteSystem, spriteManager, narcID, 84, TRUE, 28084);
}

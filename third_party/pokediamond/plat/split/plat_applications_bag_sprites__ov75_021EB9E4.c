#include "applications/bag/sprites.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"
#include "generated/pokemon_types.h"

#include "applications/bag/main.h"

#include "bag_context.h"
#include "genders.h"
#include "gx_layers.h"
#include "item.h"
#include "move_classes.h"
#include "move_table.h"
#include "sprite.h"
#include "sprite_system.h"
#include "type_icon.h"
#include "vram_transfer.h"

#include "res/graphics/bag/bag_graphics.naix"
#include "res/graphics/shop_menu/shop_gra.naix"

void InitSpriteSystem(BagController *controller);
void LoadSpriteResources(BagController *controller);
void InitSprites(BagController *controller);
static void CalcPocketHighlightMovement(BagController *controller);
u8 CalcPocketHighlightXForPocket(BagController *controller, u8 pocketIdx);
static void StepPocketHighlightMovingAnim(BagController *controller);

extern const SpriteTemplate sBagUISpriteTemplates[];

void BagUI_InitSprites(BagController *controller);

void InitSpriteSystem(BagController *controller)
{
    SpriteResourceCapacities capacities = { 0, 0, 0, 0, 0, 0 };

    controller->spriteSystem = SpriteSystem_Alloc(HEAP_ID_BAG);
    controller->spriteMan = SpriteManager_New(controller->spriteSystem);

    RenderOamTemplate oamTemplate = {
        .mainOamStart = 0,
        .mainOamCount = 0,
        .mainAffineOamStart = 0,
        .mainAffineOamCount = 0,
        .subOamStart = 0,
        .subOamCount = 0,
        .subAffineOamStart = 0,
        .subAffineOamCount = 0,
    };

    CharTransferTemplateWithModes transferTemplate = {
        .maxTasks = 12,
        .sizeMain = 1024 * 128,
        .sizeSub = 1024 * 16,
        .modeMain = GX_OBJVRAMMODE_CHAR_1D_32K,
        .modeSub = GX_OBJVRAMMODE_CHAR_1D_32K
    };

    SpriteSystem_Init(controller->spriteSystem, &oamTemplate, &transferTemplate, 32);

    SpriteSystem_InitSprites(controller->spriteSystem, controller->spriteMan, NUM_BAG_UI_SPRITES);
    SpriteSystem_InitManagerWithCapacities(controller->spriteSystem, controller->spriteMan, &capacities);
}

void LoadSpriteResources(BagController *controller);

void InitSprites(BagController *interface);

void BagUI_FreeSprites(BagController *controller);

void BagUI_TickSpriteAnimations(BagController *controller);

void BagUI_UpdateItemSprite(BagController *controller, u16 item);

void BagUI_SetHighlightSpritesPalette(BagController *controller, u8 palette);

u8 BagUI_IsPocketHighlightDoneMoving(BagController *controller);

void BagUI_StartMovingPocketHighlight(BagController *controller);

void BagUI_StepPocketHighlightMovement(BagController *controller);

void StepPocketHighlightMovingAnim(BagController *controller);

u8 CalcPocketHighlightXForPocket(BagController *controller, u8 pocketIdx);

void CalcPocketHighlightMovement(BagController *controller);

void BagUI_ShowItemCountArrows(BagController *controller, u8 position);

void BagUI_ToggleItemCountArrows(BagController *controller, u8 show);

void BagUI_UpdateTypeAndCategoryIcons(BagController *controller, u16 item, u8 draw);

void BagUI_DrawBtnShockwave(BagController *controller, s16 x, s16 y);

void BagUI_TickBtnShockwaveAnim(BagController *controller);

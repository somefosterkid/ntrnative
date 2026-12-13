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

void InitSpriteSystem(BagController *controller);

void LoadSpriteResources(BagController *controller);

void InitSprites(BagController *interface)
{
    for (u32 i = 0; i < NUM_BAG_UI_SPRITES; i++) {
        interface->sprites[i] = SpriteSystem_NewSprite(interface->spriteSystem, interface->spriteMan, &sBagUISpriteTemplates[i]);
    }

    ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_MOVING_ITEM_POS_BAR], FALSE);
    ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], FALSE);
    ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_MOVE_TYPE], FALSE);
    ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_MOVE_CATEGORY], FALSE);

    if ((interface->bagCtx->mode == 4) || (interface->bagCtx->mode == 5)) {
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_HIGHLIGHT], FALSE);
    }

    if (interface->numPockets == 1) {
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], FALSE);
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], FALSE);
    }

    BagUI_ToggleItemCountArrows(interface, FALSE);

    ManagedSprite_SetAnim(interface->sprites[BAG_SPRITE_BAG], interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].pocketType);
    ManagedSprite_SetPositionXY(interface->sprites[BAG_SPRITE_POCKET_HIGHLIGHT], CalcPocketHighlightXForPocket(interface, interface->bagCtx->currPocketIdx), 97);
    ManagedSprite_SetPositionXY(interface->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], 177, 24 + (interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos - 1) * 16);

    VecFx32 spriteScale = { FX32_ONE, FX32_ONE, FX32_ONE };
    Sprite_SetAffineScaleEx(interface->sprites[BAG_SPRITE_BAG]->sprite, &spriteScale, AFFINE_OVERWRITE_MODE_DOUBLE);
}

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

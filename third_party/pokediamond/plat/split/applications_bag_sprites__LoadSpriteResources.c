#include "pch/global_pch.h"
#define Item_FileID GetItemIndexMapping
#define Item_IconNANRFile sub_0206E70C
#define Item_IconNCERFile sub_0206E708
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
void CalcPocketHighlightMovement(BagController *controller);
u8 CalcPocketHighlightXForPocket(BagController *controller, u8 pocketIdx);
void StepPocketHighlightMovingAnim(BagController *controller);

extern const SpriteTemplate sBagUISpriteTemplates[];

void BagUI_InitSprites(BagController *controller);

void InitSpriteSystem(BagController *controller);

// D/P graphic/bag_gra.narc and graphic/shop_gra.narc member indices (Platinum numbers them differently)
enum DPBagGraSpriteMember {
    DP_bag_sprite_anim_NANR = 0,
    DP_bag_sprite_cell_NCER = 1,
    DP_bag_sprite_male_NCGR = 2,
    DP_bag_sprite_male_NCLR = 3,
    DP_pocket_selector_arrows_anim_NANR = 4,
    DP_pocket_selector_arrows_cell_NCER = 5,
    DP_pocket_selector_arrows_NCGR = 6,
    DP_ui_elements_NCLR = 16,
    DP_pocket_highlight_anim_NANR = 19,
    DP_pocket_highlight_cell_NCER = 20,
    DP_pocket_highlight_NCGR = 21,
    DP_item_highlight_anim_NANR = 22,
    DP_item_highlight_cell_NCER = 23,
    DP_item_highlight_NCGR = 24,
    DP_moving_item_pos_bar_anim_NANR = 25,
    DP_moving_item_pos_bar_cell_NCER = 26,
    DP_moving_item_pos_bar_NCGR = 27,
    DP_button_shockwave_anim_NANR = 28,
    DP_button_shockwave_cell_NCER = 29,
    DP_button_shockwave_NCGR = 30,
    DP_button_shockwave_NCLR = 31,
    DP_bag_sprite_female_NCGR = 34,
    DP_bag_sprite_female_NCLR = 35,
};

enum DPShopGraMember {
    DP_scroll_arrow_NCGR = 4,
    DP_scroll_arrow_cell_NCER = 5,
    DP_scroll_arrow_anim_NANR = 6,
    DP_sprites_NCLR = 10,
};

void LoadSpriteResources(BagController *controller)
{
    u32 bagSpriteIdx, bagPaletteIdx;

    if (controller->trainerGender == GENDER_MALE) {
        bagSpriteIdx = DP_bag_sprite_male_NCGR;
        bagPaletteIdx = DP_bag_sprite_male_NCLR;
    } else {
        bagSpriteIdx = DP_bag_sprite_female_NCGR;
        bagPaletteIdx = DP_bag_sprite_female_NCLR;
    }

    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, bagSpriteIdx, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49401);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_pocket_highlight_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49402);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_item_highlight_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49403);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_moving_item_pos_bar_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49404);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_pocket_selector_arrows_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49405);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_button_shockwave_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DSUB, 49406);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__SHOP_GRA, DP_scroll_arrow_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49408);
    SpriteSystem_LoadCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(ITEM_NONE, ITEM_FILE_TYPE_ICON), FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 49407);
    TypeIcon_LoadChar(controller->spriteSystem, controller->spriteMan, NNS_G2D_VRAM_TYPE_2DMAIN, TYPE_NORMAL, 49409);
    CategoryIcon_LoadChar(controller->spriteSystem, controller->spriteMan, NNS_G2D_VRAM_TYPE_2DMAIN, CLASS_PHYSICAL, 49410);
    SpriteSystem_LoadPlttResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, bagPaletteIdx, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 49401);
    SpriteSystem_LoadPlttResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_ui_elements_NCLR, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 49402);
    SpriteSystem_LoadPlttResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(ITEM_NONE, ITEM_FILE_TYPE_PALETTE), FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 49404);
    SpriteSystem_LoadPlttResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__SHOP_GRA, DP_sprites_NCLR, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 49405);
    TypeIcon_LoadPlttSrc(controller->spriteSystem, controller->spriteMan, NNS_G2D_VRAM_TYPE_2DMAIN, 49406);
    SpriteSystem_LoadPlttResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_button_shockwave_NCLR, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 49403);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_bag_sprite_cell_NCER, FALSE, 49401);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_pocket_highlight_cell_NCER, FALSE, 49402);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_item_highlight_cell_NCER, FALSE, 49403);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_moving_item_pos_bar_cell_NCER, FALSE, 49404);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_pocket_selector_arrows_cell_NCER, FALSE, 49405);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_button_shockwave_cell_NCER, FALSE, 49406);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_IconNCERFile(), FALSE, 49407);
    SpriteSystem_LoadCellResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__SHOP_GRA, DP_scroll_arrow_cell_NCER, FALSE, 49408);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_bag_sprite_anim_NANR, FALSE, 49401);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_pocket_highlight_anim_NANR, FALSE, 49402);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_item_highlight_anim_NANR, FALSE, 49403);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_moving_item_pos_bar_anim_NANR, FALSE, 49404);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_pocket_selector_arrows_anim_NANR, FALSE, 49405);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__PL_BAG_GRA, DP_button_shockwave_anim_NANR, FALSE, 49406);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_IconNANRFile(), FALSE, 49407);
    SpriteSystem_LoadAnimResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_GRAPHIC__SHOP_GRA, DP_scroll_arrow_anim_NANR, FALSE, 49408);
    TypeIcon_LoadAnim(controller->spriteSystem, controller->spriteMan, 49409, 49409);
}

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

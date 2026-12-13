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

void LoadSpriteResources(BagController *controller);

void InitSprites(BagController *interface);

void BagUI_FreeSprites(BagController *controller)
{
    for (u32 i = 0; i < NUM_BAG_UI_SPRITES; i++) {
        Sprite_DeleteAndFreeResources(controller->sprites[i]);
    }

    SpriteSystem_FreeResourcesAndManager(controller->spriteSystem, controller->spriteMan);
    SpriteSystem_Free(controller->spriteSystem);
}

void BagUI_TickSpriteAnimations(BagController *controller)
{
    for (u32 i = 0; i < NUM_BAG_UI_SPRITES; i++) {
        ManagedSprite_TickFrame(controller->sprites[i]);
    }
}

void BagUI_UpdateItemSprite(BagController *controller, u16 item)
{
    SpriteSystem_ReplaceCharResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_ICON), FALSE, 49407);
    SpriteSystem_ReplacePlttResObj(controller->spriteSystem, controller->spriteMan, NARC_INDEX_ITEMTOOL__ITEMDATA__ITEM_ICON, Item_FileID(item, ITEM_FILE_TYPE_PALETTE), FALSE, 49404);
}

void BagUI_SetHighlightSpritesPalette(BagController *controller, u8 palette)
{
    ManagedSprite_SetExplicitPalette(controller->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], palette);
    ManagedSprite_SetExplicitPalette(controller->sprites[BAG_SPRITE_POCKET_HIGHLIGHT], palette);
}

u8 BagUI_IsPocketHighlightDoneMoving(BagController *controller)
{
    return controller->pocketHighlight.isMoving == FALSE;
}

void BagUI_StartMovingPocketHighlight(BagController *controller)
{
    controller->pocketHighlight.currentStep = 0;
    controller->pocketHighlight.isMoving = TRUE;

    CalcPocketHighlightMovement(controller);
}

void BagUI_StepPocketHighlightMovement(BagController *controller)
{
    switch (controller->pocketHighlight.isMoving) {
    case FALSE:
        break;
    case TRUE:
        StepPocketHighlightMovingAnim(controller);
        break;
    }
}

void StepPocketHighlightMovingAnim(BagController *controller)
{
    VecFx32 pocketHighlighPos = *(Sprite_GetPosition(controller->sprites[BAG_SPRITE_POCKET_HIGHLIGHT]->sprite));

    if (controller->pocketHighlight.direction == 0) {
        pocketHighlighPos.x -= controller->pocketHighlight.positions[controller->pocketHighlight.currentStep];
    } else {
        pocketHighlighPos.x += controller->pocketHighlight.positions[controller->pocketHighlight.currentStep];
    }

    Sprite_SetPosition(controller->sprites[BAG_SPRITE_POCKET_HIGHLIGHT]->sprite, &pocketHighlighPos);
    controller->pocketHighlight.currentStep++;

    if (controller->pocketHighlight.currentStep == 8) {
        pocketHighlighPos.x = CalcPocketHighlightXForPocket(controller, controller->nextPocket) * FX32_ONE;
        Sprite_SetPosition(controller->sprites[BAG_SPRITE_POCKET_HIGHLIGHT]->sprite, &pocketHighlighPos);
        controller->pocketHighlight.isMoving = 0;
    }
}

u8 CalcPocketHighlightXForPocket(BagController *controller, u8 pocketIdx)
{
    return controller->pocketSelectorIconsX + controller->pocketSelectorIconsSpacing * pocketIdx + 6;
}

void CalcPocketHighlightMovement(BagController *controller)
{
    VecFx32 pocketHighlighterPos = *(Sprite_GetPosition(controller->sprites[BAG_SPRITE_POCKET_HIGHLIGHT]->sprite));
    fx32 targetX = CalcPocketHighlightXForPocket(controller, controller->nextPocket) * FX32_ONE;

    fx32 displacement;
    if (targetX < pocketHighlighterPos.x) {
        displacement = (pocketHighlighterPos.x - targetX) / 100;
        controller->pocketHighlight.direction = 0;
    } else {
        displacement = (targetX - pocketHighlighterPos.x) / 100;
        controller->pocketHighlight.direction = 1;
    }

    controller->pocketHighlight.positions[0] = 0;
    controller->pocketHighlight.positions[1] = displacement * 40;
    controller->pocketHighlight.positions[2] = displacement * 25;
    controller->pocketHighlight.positions[3] = displacement * 15;
    controller->pocketHighlight.positions[4] = displacement * 10;
    controller->pocketHighlight.positions[5] = displacement * 7;
    controller->pocketHighlight.positions[6] = displacement * 3;
    controller->pocketHighlight.positions[7] = 0;
}

void BagUI_ShowItemCountArrows(BagController *controller, u8 position)
{
    if (position == BAG_ITEM_COUNT_ARROWS_POS_TRASH) {
        ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_ITEM_COUNT_ARROW_UP], 220, 156);
        ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_ITEM_COUNT_ARROW_DOWN], 220, 180);
    } else {
        ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_ITEM_COUNT_ARROW_UP], 162, 108);
        ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_ITEM_COUNT_ARROW_DOWN], 162, 132);
    }

    BagUI_ToggleItemCountArrows(controller, TRUE);
}

void BagUI_ToggleItemCountArrows(BagController *controller, u8 show)
{
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM_COUNT_ARROW_UP], show);
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM_COUNT_ARROW_DOWN], show);
}

void BagUI_UpdateTypeAndCategoryIcons(BagController *controller, u16 item, u8 draw)
{
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_MOVE_TYPE], draw);
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_MOVE_CATEGORY], draw);

    if (draw == FALSE) {
        return;
    }

    u16 move = Item_MoveForTMHM(item);
    u16 moveType = MoveTable_LoadParam(move, MOVEATTRIBUTE_TYPE);
    u16 moveCategory = MoveTable_LoadParam(move, MOVEATTRIBUTE_CLASS);

    SpriteSystem_ReplaceCharResObj(controller->spriteSystem, controller->spriteMan, TypeIcon_GetNARC(), TypeIcon_GetChar(moveType), TRUE, 49409);
    ManagedSprite_SetExplicitPalette(controller->sprites[BAG_SPRITE_MOVE_TYPE], TypeIcon_GetPltt(moveType) + 6);
    SpriteSystem_ReplaceCharResObj(controller->spriteSystem, controller->spriteMan, CategoryIcon_GetNARC(), CategoryIcon_GetChar(moveCategory), TRUE, 49410);
    ManagedSprite_SetExplicitPalette(controller->sprites[BAG_SPRITE_MOVE_CATEGORY], CategoryIcon_GetPltt(moveCategory) + 6);
}

void BagUI_DrawBtnShockwave(BagController *controller, s16 x, s16 y)
{
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], TRUE);
    ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], x, y);
    ManagedSprite_SetAnimationFrame(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], 0);
    ManagedSprite_SetAnim(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], 0);
}

void BagUI_TickBtnShockwaveAnim(BagController *controller)
{
    if (ManagedSprite_GetDrawFlag(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE]) == TRUE) {
        ManagedSprite_TickNFrames(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], FX32_ONE);

        if (ManagedSprite_GetAnimationFrame(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE]) == 2) {
            ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_PRESSED_BUTTON_SHOCKWAVE], FALSE);
        }
    }
}

#include "applications/party_menu/sprites.h"

#include <nitro/gx/gx_load.h>
#include <nnsys/g2d/g2d_Image.h>

#include "constants/pokemon.h"
#include "generated/items.h"

#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "applications/pokemon_summary_screen/main.h"

#include "graphics.h"
#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "narc.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sprite_util.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/graphics/sprite_templates/party_menu.h"

void PartyMenu_InitSpriteResources(PartyMenuApplication *application);

#define SPECIES_ICON_PLTT_SLOT 3

void PartyMenu_DrawMemberSpeciesIcon(PartyMenuApplication *application, u8 slot, u16 x, u16 y, NARC *narc);

void PartyMenu_LoadMemberSpeciesIcon(PartyMenuApplication *application, u8 slot);

enum {
    SPRITE_TEMPLATE_CURSOR_NORMAL = 0,
    SPRITE_TEMPLATE_CURSOR_SWITCH,
    SPRITE_TEMPLATE_CONFIRM_BUTTON,
    SPRITE_TEMPLATE_CANCEL_BUTTON,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB0,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB1,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB2,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB3,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB4,
    SPRITE_TEMPLATE_STATUS_ICON_MEMB5,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB0,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB1,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB2,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB3,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB4,
    SPRITE_TEMPLATE_HELD_ITEM_MEMB5,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB0,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB1,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB2,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB3,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB4,
    SPRITE_TEMPLATE_BALL_SEAL_MEMB5,
    SPRITE_TEMPLATE_TOUCH_BUTTON_EFFECT,
};

extern const SpriteTemplateFromResourceHeader sSpriteTemplates[];

void PartyMenu_InitSprites(PartyMenuApplication *application);

void PartyMenu_DrawMemberPokeBall(PartyMenuApplication *application, u8 slot, u16 x, u16 y)
{
    SpriteTemplateFromResourceHeader template;
    template.resourceHeaderID = 0;
    template.x = x;
    template.y = y;
    template.z = 0;
    template.animIdx = 0;
    template.priority = 1;
    template.plttIdx = 0;
    template.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    template.dummy18 = 0;
    template.dummy1C = 0;
    template.dummy20 = 0;
    template.dummy24 = 0;

    application->sprites[PARTY_MENU_SPRITE_POKE_BALL_MEMB0 + slot] = SpriteSystem_NewSpriteFromResourceHeader(
        application->spriteSystem,
        application->spriteMan,
        &template);
}

void PartyMenu_CleanupSprites(PartyMenuApplication *application)
{
    SpriteSystem_DestroySpriteManager(application->spriteSystem, application->spriteMan);
    SpriteSystem_Free(application->spriteSystem);
}

void PartyMenu_DrawMemberStatusCondition(PartyMenuApplication *application, u8 slot, u8 icon)
{
    Sprite **pSprite = &application->sprites[PARTY_MENU_SPRITE_STATUS_ICON_MEMB0 + slot];
    if (icon == SUMMARY_CONDITION_NONE) {
        Sprite_SetDrawFlag(*pSprite, FALSE);
        return;
    }

    Sprite_SetAnim(*pSprite, icon);
    Sprite_SetDrawFlag(*pSprite, TRUE);
}

void PartyMenu_DrawMemberHeldItem(PartyMenuApplication *application, u8 slot, u16 item)
{
    Sprite **pSprite = &application->sprites[PARTY_MENU_SPRITE_HELD_ITEM_MEMB0 + slot];
    if (item == ITEM_NONE) {
        Sprite_SetDrawFlag(*pSprite, FALSE);
        return;
    }

    if (Item_IsMail(item) == TRUE) {
        Sprite_SetAnim(*pSprite, 1);
    } else {
        Sprite_SetAnim(*pSprite, 0);
    }

    Sprite_SetDrawFlag(*pSprite, TRUE);
}

void PartyMenu_DrawMemberMail(PartyMenuApplication *application, u8 slot)
{
    Sprite **pSprite = &application->sprites[PARTY_MENU_SPRITE_HELD_ITEM_MEMB0 + slot];
    Sprite_SetAnim(*pSprite, 1);
    Sprite_SetDrawFlag(*pSprite, TRUE);
}

void PartyMenu_AlignMemberHeldItem(PartyMenuApplication *application, u8 slot, s16 x, s16 y);

void PartyMenu_AlignMemberBallSeal(PartyMenuApplication *application, u8 slot);

void PartyMenu_DrawMemberBallSeal(PartyMenuApplication *application, u8 slot);

void StartSpriteAnim(Sprite *pSprite, u8 anim);

u8 CalcMemberIconAnim(PartyMenuMember *member);

void PartyMenu_UpdateMemberIcons(PartyMenuApplication *application);

void PartyMenu_UpdateCursor(PartyMenuApplication *application, u8 slot, u8 palette);

void PartyMenu_InitTouchButtonEffect(PartyMenuApplication *application, s16 x, s16 y);

void PartyMenu_UpdateTouchButtonEffect(PartyMenuApplication *application);
